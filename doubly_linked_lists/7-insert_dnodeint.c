#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - adds a new node at a given position
 * @h: address of the pointer to the first node
 * @idx: the position for the new node, starting from 0
 * @n: the number to put in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new_node;
	dlistint_t *before;
	unsigned int position = 0;

	if (h == NULL)
		return (NULL);

	if (idx == 0)
		return (add_dnodeint(h, n));

	before = *h;
	while (before != NULL && position < idx - 1)
	{
		before = before->next;
		position = position + 1;
	}

	if (before == NULL)
		return (NULL);

	if (before->next == NULL)
		return (add_dnodeint_end(h, n));

	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);

	new_node->n = n;
	new_node->prev = before;
	new_node->next = before->next;
	before->next->prev = new_node;
	before->next = new_node;

	return (new_node);
}
