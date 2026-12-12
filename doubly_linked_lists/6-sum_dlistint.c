#include "lists.h"

/**
 * sum_dlistint - adds up all the numbers in the list
 * @head: the first node of the list
 *
 * Return: the total of all the numbers, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	dlistint_t *current = head;
	int total = 0;

	while (current != NULL)
	{
		total = total + current->n;
		current = current->next;
	}

	return (total);
}
