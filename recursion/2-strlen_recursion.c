#include "main.h"

/**
 * _strlen_recursion - counts how many characters a string has, using recursion
 * @s: the string
 *
 * Return: the length of the string
 */
int _strlen_recursion(char *s)
{
	int rest_length;

	if (*s == '\0')
		return (0);

	rest_length = _strlen_recursion(s + 1);

	return (rest_length + 1);
}
