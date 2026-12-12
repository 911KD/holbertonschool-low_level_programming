#include <stdio.h>
#include <string.h>
#include "hash_tables.h"

/**
 * shash_table_create - makes a new empty sorted hash table
 * @size: how many cells the array of the table has
 *
 * Return: the new sorted hash table, or NULL if something went wrong
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *table;

	if (size == 0)
		return (NULL);

	table = malloc(sizeof(shash_table_t));
	if (table == NULL)
		return (NULL);

	table->array = calloc(size, sizeof(shash_node_t *));
	if (table->array == NULL)
	{
		free(table);
		return (NULL);
	}

	table->size = size;
	table->shead = NULL;
	table->stail = NULL;

	return (table);
}

/**
 * make_snode - makes a new node with a copy of the key and the value
 * @key: the key
 * @value: the value
 *
 * Return: the new node, or NULL if something went wrong
 */
shash_node_t *make_snode(const char *key, const char *value)
{
	shash_node_t *new_node;

	new_node = malloc(sizeof(shash_node_t));
	if (new_node == NULL)
		return (NULL);

	new_node->key = strdup(key);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (NULL);
	}

	new_node->value = strdup(value);
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (NULL);
	}

	new_node->next = NULL;
	new_node->sprev = NULL;
	new_node->snext = NULL;

	return (new_node);
}

/**
 * sorted_insert - puts a node in the sorted list at the right place
 * @ht: the sorted hash table
 * @new_node: the node to put in the sorted list
 *
 * Return: nothing
 */
void sorted_insert(shash_table_t *ht, shash_node_t *new_node)
{
	shash_node_t *current = ht->shead;

	while (current != NULL && strcmp(current->key, new_node->key) < 0)
		current = current->snext;

	if (current == NULL)
	{
		new_node->sprev = ht->stail;
		new_node->snext = NULL;
		if (ht->stail != NULL)
			ht->stail->snext = new_node;
		else
			ht->shead = new_node;
		ht->stail = new_node;
		return;
	}

	new_node->snext = current;
	new_node->sprev = current->sprev;
	if (current->sprev != NULL)
		current->sprev->snext = new_node;
	else
		ht->shead = new_node;
	current->sprev = new_node;
}

/**
 * shash_table_set - adds a key and its value to the sorted hash table
 * @ht: the sorted hash table
 * @key: the key, it can not be an empty string
 * @value: the value for the key, it can be an empty string
 *
 * Return: 1 if it worked, 0 if it failed
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	shash_node_t *current;
	shash_node_t *new_node;
	char *new_value;

	if (ht == NULL || key == NULL || value == NULL || key[0] == '\0')
		return (0);

	index = key_index((const unsigned char *)key, ht->size);

	current = ht->array[index];
	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			new_value = strdup(value);
			if (new_value == NULL)
				return (0);
			free(current->value);
			current->value = new_value;
			return (1);
		}
		current = current->next;
	}

	new_node = make_snode(key, value);
	if (new_node == NULL)
		return (0);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;
	sorted_insert(ht, new_node);

	return (1);
}

/**
 * shash_table_get - finds the value of a key in the sorted hash table
 * @ht: the sorted hash table to look in
 * @key: the key we are looking for
 *
 * Return: the value of the key, or NULL if the key is not there
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	unsigned long int index;
	shash_node_t *current;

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

/**
 * shash_table_print - prints the sorted hash table in key order
 * @ht: the sorted hash table
 *
 * Return: nothing
 */
void shash_table_print(const shash_table_t *ht)
{
	shash_node_t *current;
	int first = 1;

	if (ht == NULL)
		return;

	printf("{");
	current = ht->shead;
	while (current != NULL)
	{
		if (first == 0)
			printf(", ");
		printf("'%s': '%s'", current->key, current->value);
		first = 0;
		current = current->snext;
	}
	printf("}\n");
}

/**
 * shash_table_print_rev - prints the sorted hash table in reverse key order
 * @ht: the sorted hash table
 *
 * Return: nothing
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	shash_node_t *current;
	int first = 1;

	if (ht == NULL)
		return;

	printf("{");
	current = ht->stail;
	while (current != NULL)
	{
		if (first == 0)
			printf(", ");
		printf("'%s': '%s'", current->key, current->value);
		first = 0;
		current = current->sprev;
	}
	printf("}\n");
}

/**
 * shash_table_delete - frees the sorted hash table and everything inside it
 * @ht: the sorted hash table
 *
 * Return: nothing
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *current;
	shash_node_t *next_node;

	if (ht == NULL)
		return;

	current = ht->shead;
	while (current != NULL)
	{
		next_node = current->snext;
		free(current->key);
		free(current->value);
		free(current);
		current = next_node;
	}

	free(ht->array);
	free(ht);
}
