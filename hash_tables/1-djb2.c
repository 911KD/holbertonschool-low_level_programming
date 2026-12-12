#include "hash_tables.h"

/**
 * hash_djb2 - turns a string into a big number with the djb2 algorithm
 * @str: the string to hash
 *
 * Return: the hash number of the string
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash = 5381;
	unsigned long int i = 0;

	while (str[i] != '\0')
	{
		hash = hash * 33 + str[i];
		i = i + 1;
	}

	return (hash);
}
