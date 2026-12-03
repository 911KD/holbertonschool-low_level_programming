# Crash Report: crash_example.c

## Method

- Environment: x86-64 Ubuntu, gcc 15.2.0, glibc 2.43, Valgrind 3.26.0.
- `crash_example.c` was not modified. Suggested fixes were tested on separate
  copies.
- AI tool: Claude Code. It proposed causes and fixes before they were tested,
  then drafted this report.

## 1. Description of the crash

The program requests an array of `n = 0` integers, then writes 42 into element
0 of the result. The process is killed by signal 11 (SIGSEGV), and the shell
reports exit status 139 (128 + 11).

| Evidence | Value |
|---|---|
| Faulting statement | `nums[0] = 42;`, line 32, in `main` |
| Faulting instruction | `movl $0x2a,(%rax)` with `rax = 0` |
| Access | write of 4 bytes |
| Address | 0x0 |
| Signal code | 1 (`SEGV_MAPERR`: address not mapped) |

On a terminal, the messages from lines 27 and 28 appear before the crash. With
output redirected to a file, the file had 0 bytes: the text was still in the
stdio buffer, and the killed process never flushed it. Missing output
therefore does not prove that a line did not run.

## 2. Root cause

`main` uses the return value of `allocate_numbers` without checking it for
`NULL`. The function returns `NULL` by design when `n <= 0`, and `main` passes
`n = 0`.

No heap block exists for `nums`, so nobody owns one and there is nothing to
free. Line 32 is where the mistake becomes visible. The missing check belongs between
lines 30 and 32.

## 3. Causal chain

This chain follows from the source alone:

1. Line 25 sets `n = 0`.
2. Line 30 calls `allocate_numbers(0)`.
3. Line 9 tests `n <= 0`, which is true.
4. Line 10 returns `NULL`. Lines 12 to 19 never run, so this function does not
   call `malloc` and no array is created.
5. Line 30 stores `NULL` in `nums`, with no check afterwards.
6. Line 32 evaluates `nums[0]`, which means `*(nums + 0)`, and tries to write
   an `int` through a null pointer.
7. On this system that is a 4-byte store to address 0x0. The page is not
   mapped, so the CPU faults and the kernel sends SIGSEGV.
8. Lines 34 to 37 never run.

## 4. Why the access is invalid

```
STACK (main)                 HEAP
n    = 0                     (no block for nums)
nums = NULL (0x0) ---X       nothing to point to
```

- **Stack:** `nums` is a live, initialized local variable. Reading its value is
  valid. The pointer itself is not corrupted.
- **Heap:** no array was allocated, so no heap object is accessed. stdio may
  have its own buffer, which is unrelated.
- **Target of the write:** neither stack nor heap. A null pointer points to no
  object, so there is no `int` at that location to write to.

**Category of undefined behavior:** NULL pointer dereference (a write through a
null pointer). It is not:

- a use-after-free: no object existed, so no lifetime ended;
- a buffer overflow: there is no buffer to exceed;
- an uninitialized pointer: `nums` was explicitly assigned `NULL`.

C does not guarantee a crash for undefined behavior. The crash follows from
address 0 being unmapped on this system.

## 5. Critique of the AI suggestions

### Proposed causes

| AI proposal | Verdict | Reason |
|---|---|---|
| `allocate_numbers(0)` returns `NULL`, never checked | Correct | follows from lines 9, 10, 25, 30 and 32; gdb shows the return value is 0x0 |
| `malloc` failed because memory ran out | Incorrect here | line 12 is never reached when `n = 0` |
| Overflow of a zero-size heap block | Incorrect | no block exists, not even one of size 0 |
| Stack overflow or corruption | Incorrect | the recorded address is 0x0, `rsp` is a normal stack address, and there is no recursion or large array |

The out-of-memory idea is plausible, because an unchecked `NULL` from `malloc`
would crash the same way. It is wrong because it does not follow the value of
`n` through the code.

### Proposed fixes

| AI proposal | Tested result | Verdict |
|---|---|---|
| Check `nums` for `NULL` | error message, exit 1, no Valgrind errors | Correct |
| Set `n = 5` | exit 0, no Valgrind errors | Incomplete: hides the missing check |
| Remove the `n <= 0` guard | exit 0, Valgrind: invalid write and read | Incorrect and dangerous |
| Use `calloc` instead of `malloc` | still exit 139 | Incorrect: line never reached |

**Why removing the guard is the worst suggestion.** The AI claimed the program
would become correct. Here `malloc(0)` returned a non-null pointer and the
program printed `nums[0]=42`, so it looked fixed. Valgrind reported:

```
Invalid write of size 4
 Address 0x4a92080 is 0 bytes after a block of size 0 alloc'd
```

That pointer must not be dereferenced, because the block has no room for an
`int`. The change replaces a visible crash with a silent heap overflow. In
general `malloc(0)` may also return `NULL`.

### Incorrect prediction about optimization

The AI predicted that `-O2` would crash "at the same write". The exit status
was still 139, but the code was different:

```
movl   $0x0,0x0
ud2
```

gcc no longer stores 42, and it placed a trap instruction (`ud2`) after the
store. The AI assumed that the machine code must follow the source literally.
Because the access is undefined behavior, the compiler does not have to
preserve it. The root cause in the source is unchanged.

## 6. Suggested fix (optional, not applied)

Between lines 30 and 32:

```c
if (nums == NULL)
{
    fprintf(stderr, "allocation failed\n");
    return 1;
}
```

This handles both reasons the function can return `NULL`: an invalid `n` and a
failed `malloc`.
