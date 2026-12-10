#include "lists.h"
#include <stdlib.h>

/**
 * add_dnodeint_end - function that adds a node at the end
 *
 * @head: pointer of pointer head
 * @n: int n
 * Return: adress of the node - NULL if failure
 *
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new;
	dlistint_t *cur;

	cur = *head;

	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);
	if (*head != NULL)
	{
		while (cur->next != NULL)
			cur = cur->next;
		cur->next = new;
		new->prev = cur;
		new->next = NULL;
		new->n = n;
	}
	if (*head == NULL)
	{
		*head = new;
		new->prev = NULL;
		new->next = NULL;
		new->n = n;
	}
	return (new);
}
