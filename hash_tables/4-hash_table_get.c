#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - finds the value of a key in the hash table
 * @ht: the hash table to look in
 * @key: the key we are looking for
 *
 * Return: the value of the key, or NULL if the key is not there
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	hash_node_t *current;

	if (ht == NULL || key == NULL || key[0] == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);

	current = ht->array[index];
	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
			return (current->value);

		current = current->next;
	}

	return (NULL);
}
