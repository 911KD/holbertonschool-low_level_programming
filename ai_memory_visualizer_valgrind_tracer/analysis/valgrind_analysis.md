# Valgrind Analysis

## Method

- Tools: Valgrind 3.26.0 (Memcheck), gcc 15.2.0, glibc 2.43, x86-64 Ubuntu.
- AI tool: Claude Code. It wrote predictions before the runs and drafted this
  analysis. The predictions were checked against the source, the Valgrind
  output and `memory_maps.md`.
- The sources are unmodified unless a section says "variant".
- Build flags: `-Wall -Wextra -pedantic -std=gnu89 -g -w`. The Makefile's
  `-Werror` was left out because gcc 15 turns the use-after-free warnings of
  `aliasing_example.c` into errors. `-w` silences warnings and does not change
  the generated code.

```
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program
```

## Summary

| Program | Line | Valgrind message | Classification |
|---|---|---|---|
| `aliasing_example` | 42 | Invalid read of size 4 | use-after-free (read) |
| `aliasing_example` | 44 | Invalid write of size 4 | use-after-free (write) |
| `aliasing_example` | 45 | Invalid read of size 4 | use-after-free (read) |
| `heap_example` | 21 (allocation) | 6 bytes definitely lost | leak due to lost ownership |
| `crash_example` | 32 | Invalid write of size 4, then SIGSEGV | NULL pointer dereference |
| `crash_example` | 27 | 4,096 bytes still reachable | stdio buffer, not a program bug |
| `stack_example` | - | 0 errors | no issue detected |

No unmodified program produced an uninitialized-memory error (see section 4).

## 1. aliasing_example.c: use-after-free

### Memory object

One heap block of 20 bytes (5 ints). Line 12 allocates it, line 30 calls that
function, and line 38 frees it. After line 34 both `a` and `b` hold its address.
All three reports name this block.

### 1.1 Line 42: invalid read

```
Invalid read of size 4
   at main (aliasing_example.c:42)
 Address 0x4a92088 is 8 bytes inside a block of size 20 free'd
   at free
   by main (aliasing_example.c:38)
```

- **Size 4** is one `int`. **8 bytes inside** is index 8 / 4 = 2, so `b[2]`.
- **Violation:** the block's lifetime ended at line 38. `b` still holds the
  address, but holding an address does not keep a block alive.

### 1.2 Line 44: invalid write

- **12 bytes inside** is index 12 / 4 = 3, so `b[3] = 1234`.
- **Violation:** the program modifies memory it returned to the allocator. In a
  native run, glibc keeps its own data in those bytes (see `memory_maps.md`).
  In a larger program, the block could already belong to someone else.

### 1.3 Line 45: invalid read

- The same address as 1.2, read back as an argument to `printf`.
- It prints 1234. The value being as expected does not make the read valid:
  the write did not restart the block's lifetime.

### What Valgrind does not report

- **Line 40** uses the value of the dangling `b`, but does not dereference it.
  Memcheck checks memory accesses, so it is silent. In C the pointer value is
  indeterminate after `free`, and gcc does warn about this line.
- **Leaks:** there are none. Two allocations (the 20-byte array and a
  4,096-byte stdio buffer) have two frees. This bug is freeing too early, not
  failing to free.

## 2. heap_example.c: leak due to lost ownership

```
6 bytes in 1 blocks are definitely lost in loss record 1 of 1
   at malloc
   by person_new (heap_example.c:21)
   by main (heap_example.c:51)
```

- **Memory object:** the copy of "Alice": 5 characters plus `'\0'`, 6 bytes.
- **The reported lines are where it was allocated**, not where the bug is.
- **Cause:** line 69 calls `person_free_partial(alice)`, which frees the
  `Person` at line 41 without freeing `p->name`. The only stored copy of the
  name's address was inside that `Person`. The name's lifetime has not ended,
  but no pointer to it remains, so it can no longer be freed.
- **Why Bob does not leak:** lines 66 and 67 free `bob->name`, then `bob`.
- **Why it is not an invalid access:** nothing reads the freed `Person`.

Check of the totals: 16 + 6 + 16 + 4 bytes for the program, plus 4,096 for
stdio, is 4,138 bytes. That matches `5 allocs, 4 frees, 4,138 bytes`.

### Checks with variants

| Variant | Result |
|---|---|
| A: `free(p->name)` before `free(p)` | 0 errors, 5 allocs, 5 frees |
| B: line 69 removed | 16 bytes definitely lost, 6 bytes indirectly lost |

Variant A confirms the cause. Variant B shows the meaning of the categories.
There the lost `Person` still contains a pointer to the name, so the name is
*indirectly* lost. In the original, the `Person` is already freed, so the name
is *definitely* lost by itself.

## 3. crash_example.c: NULL pointer dereference

```
Invalid write of size 4
   at main (crash_example.c:32)
 Address 0x0 is not stack'd, malloc'd or (recently) free'd
Process terminating with default action of signal 11 (SIGSEGV)
```

- **Memory object:** none. `n` is 0, so `allocate_numbers` returns `NULL` at
  line 10, before reaching its `malloc`.
- **Misuse:** `main` does not check the result, and `nums[0] = 42` writes to
  address 0x0, which is not mapped.
- **Not a use-after-free:** no array ever existed, so no lifetime ended.
- **4,096 bytes still reachable:** allocated by stdio for the output of line 27
  (the stack goes through `_IO_file_doallocate`). The crash prevented normal
  exit cleanup. It is not an ownership error in this program.

The "stack overflow (unlikely but possible)" text is a generic Valgrind hint.
The address 0x0 and the single `main` frame do not support it.

## 4. Uninitialized memory

With `--track-origins=yes`, none of the programs reported uninitialized use.
`stack_example` leaves 14 of the 16 bytes of `local_buf` unwritten, but never
reads their values. An uninitialized byte alone does not trigger a report.

**Variant:** printing `local_buf[5]` with `%d` gave 32 errors from 4 contexts,
all with this origin:

```
Uninitialised value was created by a stack allocation
   at dump_frame (stack_example variant, line 4)
```

`dump_frame` runs 8 times, and each run triggers the 4 contexts: 8 * 4 = 32.
Here the object is alive; its value was simply never set. This is different
from use-after-free, where the object itself is gone.

## 5. AI mistakes and corrections

### 5.1 "With --freelist-vol=0 the block is no longer described as free'd" (incorrect)

- **AI prediction:** Memcheck keeps freed blocks in a queue so it can recognize
  them. With a queue size of 0, the reports would lose the "free'd" details.
- **Check:** the run printed the same three errors, still with "inside a block
  of size 20 free'd".
- **Why it is incorrect:** it assumed that a size of 0 makes Memcheck forget a
  block immediately. The run shows that this block was still remembered.
- **Correction:** the classification comes from the observed report. This
  test does not show exactly when Memcheck forgets a block.

### 5.2 "The uninitialized read is one conditional jump at the printf line" (incorrect)

- **AI prediction:** the variant in section 4 reports a conditional jump at the
  `printf` line in `dump_frame`.
- **Check:** the first report was `Use of uninitialised value of size 8`, in
  `_itoa_word` inside glibc. There were 4 contexts: that one and three
  conditional jumps. `dump_frame` appears lower in each stack trace.
- **Why it is incorrect:** Memcheck lets uninitialized values be copied and
  reports when they affect a branch, an address or a system call. `printf`
  converting the number is where that first happens.
- **Correction:** the top frame shows where the value was used. To find the
  cause, follow the trace down to our code and read the origin lines.

### 5.3 Confirmed predictions

- Three errors in `aliasing_example`, on lines 42, 44 and 45, not line 40.
- Adding `free(b)` at the end (variant) gives `Invalid free()`. The totals
  become 2 allocs and 3 frees, yet Valgrind still prints "no leaks are
  possible". So that message must not be read as "no memory errors".
- Variants A and B of section 2.
