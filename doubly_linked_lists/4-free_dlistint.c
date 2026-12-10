#include "lists.h"
#include <stdlib.h>

/**
 * free_dlistint - function that frees a dlistint
 *
 * @head: pointer to the first node
 *
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *cur;
	dlistint_t *tmp;

	cur = head;
	if (head == NULL)
		return;
	while (cur->next != NULL)
		cur = cur->next;
	while (cur != NULL)
	{
		tmp = cur->prev;
		free(cur);
		cur = tmp;
	}
}
