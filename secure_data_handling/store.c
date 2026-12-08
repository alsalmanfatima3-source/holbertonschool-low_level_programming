#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes an empty store
 * @st: store to initialize
 */
void store_init(store_t *st)
{
	if (st != NULL)
		st->head = NULL;
}

/**
 * node_create - allocates a node for a session
 * @s: session to store
 *
 * Return: new node or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (n == NULL)
		return (NULL);

	n->sess = s;
	n->next = NULL;

	return (n);
}

/**
 * store_add - inserts a session into the store
 * @st: destination store
 * @s: session to insert
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (s == NULL)
		return (0);

	if (st == NULL || s->id == NULL)
	{
		session_destroy(s);
		return (0);
	}

	cur = st->head;

	while (cur != NULL)
	{
		if (cur->sess == s)
			return (0);

		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}

		cur = cur->next;
	}

	n = node_create(s);
	if (n == NULL)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;

	return (1);
}

/**
 * store_get - finds a session by its identifier
 * @st: store to search
 * @id: session identifier
 *
 * Return: matching session or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (st == NULL || id == NULL)
		return (NULL);

	cur = st->head;

	while (cur != NULL)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);

		cur = cur->next;
	}

	return (NULL);
}

/**
 * store_delete - removes a session from the store
 * @st: store to modify
 * @id: identifier of the session to remove
 * @out: receives ownership, or NULL to destroy session
 *
 * Return: 1 if removed, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;
	session_t *removed;

	if (out != NULL)
		*out = NULL;

	if (st == NULL || id == NULL)
		return (0);

	prev = NULL;
	cur = st->head;

	while (cur != NULL)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev != NULL)
				prev->next = cur->next;
			else
				st->head = cur->next;

			removed = cur->sess;
			free(cur);

			if (out != NULL)
				*out = removed;
			else
				session_destroy(removed);

			return (1);
		}

		prev = cur;
		cur = cur->next;
	}

	return (0);
}

/**
 * store_destroy - safely clears all store nodes and sessions
 * @st: store to clear
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;
	session_t *s;

	if (st == NULL)
		return;

	cur = st->head;
	st->head = NULL;

	while (cur != NULL)
	{
		next = cur->next;
		s = cur->sess;

		cur->next = NULL;
		cur->sess = NULL;

		if (s != NULL)
			session_destroy(s);

		free(cur);
		cur = next;
	}
}
