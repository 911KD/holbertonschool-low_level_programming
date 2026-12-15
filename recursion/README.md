# Recursion

This is my Holberton project about recursion.
A recursive function is a function that calls itself, every call works on a
smaller part of the problem, and it stops at a base case.

## Files

- `main.h` : the prototypes
- `_putchar.c` : prints one character
- `0-puts_recursion.c` : prints a string and a new line, using recursion
- `1-print_rev_recursion.c` : prints a string backwards, using recursion
- `2-strlen_recursion.c` : counts how many characters a string has, using recursion
- `3-factorial.c` : finds the factorial of a number, using recursion
- `4-pow_recursion.c` : finds x to the power of y, using recursion
- `5-sqrt_recursion.c` : finds the natural square root of a number, using recursion
- `6-is_prime_number.c` : checks if a number is a prime number, using recursion

## How I compile

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 _putchar.c 0-main.c 0-puts_recursion.c -o 0-puts_recursion
```
