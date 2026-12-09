#include "lists.h"

/**
 * dlistint_len - function that returns the number of elements in a linked list
 *@h: pointer to the first node of the linked list
 *
 * Return: the number of elements in the list
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t count;

	count = 0;

	while (h != NULL)
	{
		count++;
		h = h->next;
	}
	return (count);
}
