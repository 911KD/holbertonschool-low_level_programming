# Memory Maps

## Method

- Programs: `stack_example.c`, `aliasing_example.c` and `heap_example.c`.
- AI tool: Claude Code. It wrote predictions before any program was run, then
  drafted these maps. The predictions were checked against program output,
  gdb and Valgrind.
- Environment: x86-64 Ubuntu, gcc 15.2.0, glibc 2.43, Valgrind 3.26.0.
- Build: the Makefile flags. gcc 15 rejects `aliasing_example.c` under
  `-Werror` because of `-Wuse-after-free`, so that program was built without
  changing its source:

```
make CFLAGS="-Wall -Wextra -Werror -pedantic -std=gnu89 -g -Wno-error=use-after-free"
```

Addresses change between runs because of address randomization. The relations
between addresses are what matter. Offsets described as "observed" belong to
this build and are not guaranteed by C.

## Lifetime and ownership at a glance

| Object | Where | Lifetime ends | Who must free it |
|---|---|---|---|
| `marker`, `local_int`, `local_buf` | stack | when their function call returns | nobody (automatic) |
| `a`, `b`, `alice`, `bob` (the pointers) | stack | when `main` returns | nobody (automatic) |
| 20-byte array | heap | line 38, `free(a)` | `main`, once, through `a` or `b` |
| Bob's `Person` and name | heap | lines 67 and 66 | `main` |
| Alice's `Person` | heap | line 41, called from line 69 | `main`, through `person_free_partial` |
| Alice's name | heap | never freed: leak | `main` should have, before line 69 |

A pointer and the block it points to have separate lifetimes. `free` ends the
block's lifetime and leaves the pointer variable dangling. A function return
ends the lifetime of its local variables, but not of heap blocks.

## 1. stack_example.c

All the program's own variables are on the stack. It never calls `malloc`
itself (`printf` may allocate an internal buffer). The strings `"enter"` and
`"exit"` are literals in static storage: `label` is a stack variable that
points to them.

### Lifetimes

| Object | Created | Destroyed |
|---|---|---|
| `depth`, `max_depth`, `marker` | each call of `walk_stack` | when that call returns |
| `label`, `depth`, `local_int`, `local_buf`, `p_local` | each call of `dump_frame` | when that call returns |
| string literals | program start | program end |

`p_local` points to `local_int` in the same frame, so both die together and
`p_local` never dangles while it exists. Only `local_buf[0]` and
`local_buf[1]` are written; the other 14 bytes are indeterminate, and the
program never reads them.

### Map at the deepest point: inside dump_frame("enter", 3)

The stack grows toward lower addresses.

```
high  main
      walk_stack(0, 3)    marker = 0    at 0x7ffec090c794   suspended, line 26
      walk_stack(1, 3)    marker = 10   at 0x7ffec090c764   suspended, line 26
      walk_stack(2, 3)    marker = 20   at 0x7ffec090c734   suspended, line 26
      walk_stack(3, 3)    marker = 30   at 0x7ffec090c704   suspended, line 22
      dump_frame("enter", 3)
          local_buf = "D"               at 0x7ffec090c6c0
          local_int = 103               at 0x7ffec090c6b4
low       p_local   = 0x7ffec090c6b4 ----> local_int
```

gdb's backtrace at this point shows the same six frames. All four `marker`
variables are alive at once: they are four objects sharing one name. Each is
0x30 (48) bytes below the previous one in this build.

### Step by step

| Step | Live walk_stack frames | `marker` values |
|---|---|---|
| enter depth 0 | 1 | 0 |
| enter depth 1 | 2 | 0, 10 |
| enter depth 2 | 3 | 0, 10, 20 |
| enter depth 3 | 4 | 0, 10, 20, 30 |
| depth 3 returns | 3 | 0, 10, 20 |
| depth 2 returns | 2 | 0, 10 |
| depth 1 returns | 1 | 0 |
| depth 0 returns | 0 | none |

Recursion stops when `depth < max_depth` is false, at depth 3. Each `marker`
prints the same address and value on entry and exit, because its frame stayed
alive while the deeper calls ran.

### Same address does not mean same object

`dump_frame("enter", 3)` and `dump_frame("exit", 3)` both print
`&local_int = 0x7ffec090c6b4`. They are two calls, so there are two
`local_int` objects. The first died when its call returned, and the second
was later created in the reused stack space.

## 2. aliasing_example.c

`a`, `b` and `n` are in `main`'s stack frame. In gdb, `&a` is 0x7fffffffd530
and `&b` is 0x7fffffffd538: two separate pointer variables. The array is one
heap block of 5 * 4 = 20 bytes.

### Step by step

**After line 26: no heap array yet**

```
STACK                  HEAP
a = NULL               (no array)
b = NULL
n = 5
```

**Inside make_numbers, after its loop**

```
STACK                              HEAP
main:          a = NULL            0x55555555a020
               b = NULL            [0][11][22][33][44]   20 bytes, allocated
make_numbers:  arr ------------------^
```

`arr` is a stack variable that dies at the return. The block does not die with
it, because heap lifetime ends only with `free`. The returned address passes
responsibility for the block to `main`.

**After line 34, `b = a`**

```
STACK                              HEAP
a = 0x55555555a020 ---+
                      +----------> [0][11][22][33][44]   allocated
b = 0x55555555a020 ---+
```

The assignment copies an address, not the array. There is one block, so
exactly one `free` is needed, through either alias. This program uses `a`.

**After line 38, `free(a)`**

```
STACK                              HEAP
a = 0x55555555a020 (dangling) -+
                               +-> [ block lifetime has ended ]
b = 0x55555555a020 (dangling) -+
```

`free` receives a copy of the address and cannot change `a` or `b`. gdb still
shows the old address in both. Under the C standard their values are now
indeterminate. Setting `a = NULL` would not fix `b`.

### What the freed bytes contained

gdb output on this machine, reading the block as `int`:

| Moment | [0] | [1] | [2] | [3] | [4] |
|---|---|---|---|---|---|
| before `free` | 0 | 11 | 22 | 33 | 44 |
| after `free` | 1431655770 | 5 | 1185494682 | -585784050 | 44 |
| after line 44 | 1431655770 | 5 | 1185494682 | 1234 | 44 |

The first 16 bytes changed at `free`. This is consistent with glibc's tcache,
which stores a list pointer and an 8-byte key in a freed chunk. Element [4]
lies beyond those bytes and still shows its old value, but reading it would be
just as invalid.

### Invalid operations

| Line | Operation | Problem | Valgrind |
|---|---|---|---|
| 40 | prints the value of `b` | uses an indeterminate pointer, without dereferencing it | nothing |
| 42 | reads `b[2]` | reads 4 bytes of a freed block, at offset 8 | Invalid read of size 4 |
| 44 | writes `b[3]` | writes 4 bytes of a freed block, at offset 12 | Invalid write of size 4 |
| 45 | reads `b[3]` | reads 4 bytes of a freed block, at offset 12 | Invalid read of size 4 |

The program exits with status 0 and Valgrind reports no leak. Neither means it
is correct: the pages are still mapped, so the hardware does not fault, but the
accesses are undefined behavior. The write at line 44 also overwrote part of
the data stored there after `free`.

The fix is to call `free` after the last use through any alias.

## 3. heap_example.c

`alice` and `bob` are pointers in `main`'s stack frame. Each `Person` (16
bytes) and each name is a separate heap block.

**Before line 66**

```
STACK                    HEAP
alice = ..a020 --------> Person { name = ..a040, age = 30 }   16 bytes
                                    |
                                    +--> ..a040 "Alice\0"      6 bytes
bob   = ..a060 --------> Person { name = ..a080, age = 41 }   16 bytes
                                    |
                                    +--> ..a080 "Bob\0"        4 bytes
```

(`..a020` is short for 0x55555555a020.)

Each `Person` owns its name, so the name must be freed before the only stored
copy of its address is lost.

| Line | Freed | State |
|---|---|---|
| 66 | `bob->name` | the `Person` is still alive, but its `name` dangles |
| 67 | `bob` | both of Bob's blocks are released; `bob` dangles |
| 69 | `alice` only, inside `person_free_partial` | "Alice" is still allocated and no valid pointer to it remains |

**After line 69**

```
STACK                    HEAP
alice (dangling)         [ Person: freed ]
bob   (dangling)         [ "Alice\0": 6 bytes, still allocated, unreachable ]
```

Inside `person_free_partial`, `p` is another alias of `alice`. Freeing through
`p` ends the lifetime of the block `alice` points to. The parameter disappears
when the function returns; `alice` keeps the old address.

Valgrind: `6 bytes in 1 blocks are definitely lost`, allocated at line 21 and
called from line 51. The fix is `free(p->name)` before `free(p)`.

## 4. AI mistakes and corrections

### 4.1 "b[2] prints garbage, not 22" (incorrect)

- **AI prediction:** after `free`, `b[2]` holds allocator data, so it prints
  garbage instead of 22.
- **Check:** three normal runs printed -90502673, -916810857 and -2104078205.
  Under Valgrind the same binary printed **22**.
- **Why it was wrong:** it treated one allocator's behavior as a property of
  the program. Memcheck replaces `malloc` and `free` with its own versions and
  left these bytes unchanged.
- **Correction:** reading `b[2]` is undefined behavior, so no value can be
  promised. Seeing 22 does not show that the block is still alive.

### 4.2 "The heap chunks are 32 bytes apart" (incomplete)

- **AI prediction:** the four blocks in `heap_example` are 32 bytes apart.
- **Check:** natively yes (`..020`, `..040`, `..060`, `..080`). Under Valgrind
  they are 80 bytes apart (`..080`, `..0d0`, `..120`, `..170`).
- **Why it was incomplete:** spacing depends on the allocator, and C does not
  promise that separate `malloc` calls return adjacent blocks.
- **Correction:** the maps use distances only as observations. Ownership is
  described by pointers, never by adjacency.

### 4.3 "The provided Makefile builds every program" (incorrect)

- **AI assumption:** running `make` would build all four programs.
- **Check:** gcc 15.2.0 stopped on `aliasing_example.c` with four
  `-Werror=use-after-free` errors (lines 40, 42, 44 and 45).
- **Why it was wrong:** it assumed only Valgrind could find this bug. The
  compiler also detects it.
- **Correction:** the build command in the Method section. The compiler also
  flagged line 40, which Valgrind does not report because nothing is
  dereferenced there.

### 4.4 "Each marker is exactly 48 bytes lower" (misleading)

- **AI prediction:** every deeper `marker` is exactly 48 bytes lower.
- **Check:** the measurements do show 48 bytes.
- **Why it was misleading:** 48 is this compiler's frame size (32 bytes
  reserved, plus the saved `rbp` and return address). Other flags or compilers
  can change it.
- **Correction:** what holds in general is that each active call has its own
  `marker`.
