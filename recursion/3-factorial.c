#include "main.h"

/**
 * factorial - finds the factorial of a number, using recursion
 * @n: the number
 *
 * Return: the factorial of n, or -1 if n is lower than 0
 */
int factorial(int n)
{
	int smaller_factorial;

	if (n < 0)
		return (-1);

	if (n == 0)
		return (1);

	smaller_factorial = factorial(n - 1);

	return (n * smaller_factorial);
}
