#include "main.h"

/**
 * _pow_recursion - finds x to the power of y, using recursion
 * @x: the base number
 * @y: the power
 *
 * Return: x to the power of y, or -1 if y is lower than 0
 */
int _pow_recursion(int x, int y)
{
	int smaller_power;

	if (y < 0)
		return (-1);

	if (y == 0)
		return (1);

	smaller_power = _pow_recursion(x, y - 1);

	return (x * smaller_power);
}
