#include <stdio.h>
#include "lists.h"

/**
 * print_dlistint - prints all the numbers in the list
 * @h: the first node of the list
 *
 * Return: how many nodes there are
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t nodes = 0;
	const dlistint_t *current = h;

	while (current != NULL)
	{
		printf("%d\n", current->n);
		nodes = nodes + 1;
		current = current->next;
	}

	return (nodes);
}
