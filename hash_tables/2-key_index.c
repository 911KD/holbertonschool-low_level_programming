#include "hash_tables.h"

/**
 * key_index - finds the cell of the array where a key goes
 * @key: the key
 * @size: how many cells the array of the hash table has
 *
 * Return: the index of the cell for this key
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;
	unsigned long int index;

	if (size == 0)
		return (0);

	hash = hash_djb2(key);
	index = hash % size;

	return (index);
}
