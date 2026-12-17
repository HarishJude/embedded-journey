# Day 4 Notes: Heap Memory, Leaks, Scope

## 1. Stack vs heap
- Stack: local variables live here. Automatic cleanup when the
  function returns. Small, fast, LIFO.
- Heap: blocks from malloc/calloc/realloc. I must free them myself.
  Bigger and flexible, but can leak or fragment.
- A pointer variable like `p` lives on the stack. The block it
  points to lives on the heap.

## 2. malloc, calloc, memset
- `malloc(n)` returns a block with INDETERMINATE contents.
  Zeros I saw were luck, not a guarantee. Reading it is undefined
  behavior.
- `calloc(count, size)` returns a ZEROED block and checks that
  count * size does not overflow.
- `memset(p, 0, count * sizeof *p)` zeroes a block manually.
  It counts BYTES, not elements, and fills each byte with the
  value, so use it for 0 (or -1) only.
- Always check for NULL. If malloc fails and I do not check, the
  program crashes by writing through NULL.
- Write `sizeof *p`, not `sizeof(int)`, so the type cannot drift.

## 3. realloc and the tmp pattern
- Wrong: `p = realloc(p, n);` If realloc fails it returns NULL
  and the old block is still valid. I overwrite p and lose it.
- Right:
  `int *tmp = realloc(p, n); if (tmp == NULL) {free(p); ...}
   p = tmp;`
- Update `capacity` only AFTER success.
- realloc may return a different address because it may need to
  move the block to a larger free space. It copies my data.
- Growing by doubling means few copies (3 for 10 items).

## 4. free and dangling pointers
- `free(p)` releases the BLOCK. The pointer `p` still holds the
  old address: a dangling pointer.
- Using it after free is undefined behavior (use-after-free).
- Freeing twice corrupts the allocator (double free).
- Safe habit: `free(p); p = NULL;` since `free(NULL)` does nothing.
- Writing past the block (`p[4]` on a 4-element block) is a heap
  buffer overflow. Valgrind reports "Invalid write".

## 5. Memory leaks (leak_demo.c)
- Allocating 100 bytes 5 times without free gives:
  "definitely lost: 500 bytes in 5 blocks".
- Reassigning `p = malloc(...)` in a loop loses the earlier
  blocks, because no pointer points to them anymore.
- Valgrind categories: definitely lost (fix always), indirectly
  lost (reachable only through a lost block), possibly lost
  (pointer into the middle of a block), still reachable (a live
  pointer exists at exit).
- Fix: free inside the loop, or store the pointers and free them
  after.
- Leaks matter more in firmware: little RAM, and the device runs
  for months with nobody restarting it.

## 6. Reading valgrind
- Command: `valgrind --leak-check=full --track-origins=yes ./prog`
- Read the stack trace for MY file name and line numbers, not
  the library frames.
- calloc_demo: valgrind reported 20 errors (5 ints x 4 contexts)
  for reading uninitialised malloc memory, even though the values
  printed as 0.
- gcc `-Wall -Wextra` warned about the same bug at compile time.
  Compiler and valgrind catch different things.
- Heap math: total bytes = sum of every requested block.
  grow_array: 8 + 16 + 32 + 64 = 120, plus 1,024 for the hidden
  printf buffer = 1,144.
- A realloc counts as one alloc and one free in valgrind.

## 7. printf buffer
- The first printf allocates a ~1,024-byte output buffer.
- It is reused, not a limit. Longer output is flushed in chunks.
- Buffered output appears on `\n`, when the buffer fills, on
  `fflush(stdout)`, or at exit. Text can be lost if the program
  crashes before the flush.
- This is not a buffer overflow. That is when MY array is too
  small.

## 8. Scope (Ch 13)
- File scope: declared outside any function. Visible from its
  declaration to the end of the file.
- Block scope: declared inside `{ }`. Visible from the
  declaration to the closing brace.
- Shadowing: an inner variable with the same name hides the outer
  one while the block is open. The outer value returns after the
  block. Risky because I may edit the wrong variable.
- A local `global_value` hides the global only inside `main`.
  `show_global()` still sees the real global.
- A variable's scope starts at its declaration, not at the top
  of the function.
- A `for (int i ...)` variable exists only inside the loop.
  Using it after gives "'i' undeclared".
- `-Wshadow` makes gcc warn about shadowing.

## 9. Why firmware avoids malloc
- Tiny RAM (20 KB to 128 KB) and fragmentation wastes it.
- malloc can fail at any time and there may be no recovery.
- Allocation time varies, which hurts real-time behavior.
- MISRA and safety standards forbid it. Use static or fixed-size
  buffers.

## Mistakes I made and fixed
- Thought the stack stores only pointers. It stores the actual
  local variables.
- Thought an unchecked malloc leaks. It crashes. Leaks come from
  forgetting free, or from the `p = realloc(p, ...)` mistake.
- Thought calloc_demo's zeros from malloc were normal. They are
  luck.
- grow_array.c: my first version grew right after the block
  filled, used two counters that moved together, and printed a
  hardcoded 10. Simplified: one loop, grow only when
  `count == capacity`, print `i