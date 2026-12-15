#include "main.h"

/**
 * check_divisor - tries the divisors one by one to see if n is prime
 * @n: the number we are checking
 * @divisor: the divisor we are trying now
 *
 * Return: 1 if no divisor divides n, 0 if one does
 */
int check_divisor(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);

	if (n % divisor == 0)
		return (0);

	return (check_divisor(n, divisor + 1));
}

/**
 * is_prime_number - checks if a number is a prime number
 * @n: the number
 *
 * Return: 1 if n is a prime number, 0 if it is not
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (check_divisor(n, 2));
}
