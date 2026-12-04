# Day 2 Notes: Pointers, Arrays, Strings

## 1. What a pointer is
- A pointer is a variable that stores a memory address.
- `int x = 5;` is a variable. `&x` is its address.
- `int *p = &x;` declares a pointer to int that holds x's address.
- `*p` (dereference) means "the value at the address in p".
  `*p = 10;` changes x.
- Print an address with `%p` and a cast: `printf("%p\n", (void *)&x);`
- Pointer size depends on the machine: 8 bytes on my laptop,
  4 bytes on the STM32.

## 2. C passes arguments by value
- A function gets a copy of each argument.
- `swap_by_value(a, b)` swaps only its own copies, so the originals
  in main stay unchanged.
- `swap(int *a, int *b)` receives the addresses, so `*a` and `*b`
  change the originals.
- To let a function modify a caller's variable, pass its address.

## 3. Arrays
- An array is a block of same-type elements stored side by side.
- Length trick: `sizeof(array) / sizeof(array[0])`.
  This works only in the scope where the array is declared.
- When passed to a function, an array decays to a pointer to its
  first element. Inside the function, `sizeof` gives the pointer size
  (8), not the array size. So I pass the length as a second argument.
- C does not check array bounds. Reading or writing past the end is
  undefined behavior: it may crash, corrupt other data, or seem fine.

## 4. Reversing an array in place
- Use two indexes: `i = 0`, `j = length - 1`.
- While `i < j`: swap `array[i]` and `array[j]`, then `i++`, `j--`.
- The loop stops at `i < j` because the swaps meet in the middle.
  An 8-element array needs only 4 swaps. If I swapped all 8 pairs,
  each pair would be swapped twice and the array would return to its
  original order.
- Printing an array backwards is not the same as reversing it.
  The array itself must change.

## 5. Strings
- C has no string type. A string is a `char` array ending with `'\0'`.
- `"hello"` takes 6 bytes (5 letters plus the terminator).
- `strlen` counts characters up to, but not including, `'\0'`.
- My `my_strlen(const char *s)` loops until `s[count] == '\0'`.
  An empty string `""` returns 0 because the loop never runs.
- `const char *` means the function promises not to modify the string.

## Mistakes I made and fixed
- reverse_array.c: first version printed the array backwards without
  changing it. Fix: swap elements in place, then print forward.
- swap.c: I printed inside the swap functions, which hid the failure of
  the by-value version. Fix: print in main after each call.

## valgrind results
(paste the summary line from running each program under valgrind)

## Commands
- `gcc -Wall -Wextra -g file.c -o file && ./file`
- `valgrind ./file`