#include "lists.h"

/**
 * get_dnodeint_at_index - finds the node at a given position
 * @head: the first node of the list
 * @index: the position of the node we want, starting from 0
 *
 * Return: the node at that position, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	dlistint_t *current = head;
	unsigned int position = 0;

	while (current != NULL)
	{
		if (position == index)
			return (current);

		position = position + 1;
		current = current->next;
	}

	return (NULL);
}
