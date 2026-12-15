#include "main.h"

/**
 * find_sqrt - tries the numbers one by one to find the square root
 * @n: the number we want the square root of
 * @guess: the number we are trying now
 *
 * Return: the square root of n, or -1 if n does not have one
 */
int find_sqrt(int n, int guess)
{
	if (guess > n / guess)
		return (-1);

	if (guess * guess == n)
		return (guess);

	return (find_sqrt(n, guess + 1));
}

/**
 * _sqrt_recursion - finds the natural square root of a number
 * @n: the number
 *
 * Return: the square root of n, or -1 if n does not have one
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	if (n == 0)
		return (0);

	return (find_sqrt(n, 1));
}
