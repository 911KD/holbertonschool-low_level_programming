#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - frees all the nodes of the list
 * @head: the first node of the list
 *
 * Return: nothing
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *current = head;
	dlistint_t *next_node;

	while (current != NULL)
	{
		next_node = current->next;
		free(current);
		current = next_node;
	}
}
