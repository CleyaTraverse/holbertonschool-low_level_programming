#include "lists.h"
#include <stdlib.h>

/**
 * add_dnodeint - adds a node at the beginning of a dlist
 *
 * @**head: pointer of pointer head
 * @n: int to put in the node in the n field
 *
 * Return: adress of the new node
 */
 dlistint_t *add_dnodeint(dlistint_t **head, const int n)
 {
	dlistint_t *new;
	
	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);

	new->n = n;
	new->prev = NULL;
	if (*head != NULL)
	{
		(*head)->prev = new;
		new->next = *head;
 	}
	if (*head == NULL)
		new->next = NULL;
	*head = new;
	return (new);
}
