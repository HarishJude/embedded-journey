# Day 3 Notes: Pointer Arithmetic and Structs

## 1. Pointer arithmetic
- `p + 1` moves by `sizeof(*p)` bytes, not by 1 byte. For an `int *`
  that is 4 bytes, so `*(p + 1)` lands exactly on the next element.
  The pointer's type tells the compiler the step size.
- `a[i]` is shorthand for `*(a + i)`. They mean the same thing.
- `p++` moves a pointer to the next element, so a pointer can walk
  an array by itself.
- A pointer one past the end of an array (`a + 6` for a 6-element
  array) is legal to hold and compare, but reading `*(a + 6)` is
  undefined behavior.
- After my `*(d++)` loop, `d` pointed one past the end and was no
  longer usable. A separate loop pointer `p` keeps `a` untouched.

## 2. Subtracting pointers (ptr_diff.c)
- `p2 - p1` (with `p1 = &a[1]`, `p2 = &a[5]`) gave 4: the number of
  elements between them.
- Casting both to `char *` gave 16: the number of bytes.
- C divides the byte difference by `sizeof(int)` for typed pointers.
  With `char *`, each element is 1 byte, so no division happens.
- Print pointer differences with `%td`.

## 3. Structs: `.` versus `->`
- Use `.` on a struct variable: `pt.x`.
- Use `->` on a pointer to a struct: `p->x`.
  `p->x` is shorthand for `(*p).x`.
- In point.c, `main` uses `pt.x` and the functions use `p->x`.
- `const struct point *p` promises a function will not modify the
  struct. Use it for read-only functions like `print_point`.
- Designated initializers like `{.x = 3, .y = 4}` name the members.

## 4. Why pass a struct by pointer
- Passing by value copies the whole struct on every call. That cost
  grows with struct size and wastes limited stack and RAM on a
  microcontroller.
- A pointer passes only an address (4 or 8 bytes).
- A pointer lets the function modify the original (`move_point`).
- Add `const` when the function should only read.

## 5. Padding and alignment (struct_size.c)
- Results: `struct a` = 12 bytes, `struct b` = 8 bytes (same members).
- Rule 1: each member starts at an address that is a multiple of
  its own size (`int` at 0, 4, 8, ...).
- Rule 2: the struct's total size is rounded up to a multiple of
  its largest member's alignment, so arrays of structs stay aligned.
- struct a: c1 at 0, 3 bytes padding, x at 4, c2 at 8, 3 bytes
  padding at the end = 12.
- struct b: x at 0, c1 at 4, c2 at 5, 2 bytes padding = 8.
- `offsetof(struct a, x)` = 4 and `offsetof(struct a, c2)` = 8.
- Declare members from largest to smallest to waste less RAM.
- Some CPUs, like Cortex-M0+, fault on unaligned access, so
  compilers pad by default.

## 6. Array of structs (students.c)
- An array of structs works like any array: `s[i].gpa`.
- A function can take `const struct student *s, int n` and use
  `s[i]` because indexing works on pointers too.
- `best_student` returns an index, not a copy of the struct.

## Mistakes I made and fixed
- ptr_walk.c: all three headings said "array notation". Fixed the
  labels and added `%p` output to see the 4-byte steps.
- point.c: `print_point` should take `const struct point *`.

## valgrind results
(paste the summary line for each program)

## Commands
- `gcc -Wall -Wextra -g file.c -o file && ./file`
- `valgrind ./file`