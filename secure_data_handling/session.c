#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - allocates an independent session
 * @id: identifier to copy
 * @uid: user identifier
 * @data: initial data
 * @data_len: initial data length
 *
 * Return: new session or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (id == NULL || (data_len > 0 && data == NULL))
		return (NULL);

	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);

	s->id = strdup(id);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}

	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}

		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return (s);
}

/**
 * session_set_data - safely replaces the session data buffer
 * @s: session to update
 * @data: replacement data
 * @data_len: replacement data length
 *
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data,
		     size_t data_len)
{
	unsigned char *new_data;

	if (s == NULL)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (data == NULL)
		return (0);

	new_data = malloc(data_len);
	if (new_data == NULL)
		return (0);

	memcpy(new_data, data, data_len);
	free(s->data);
	s->data = new_data;
	s->data_len = data_len;

	return (1);
}

/**
 * session_destroy - releases session-owned allocations
 * @s: session to destroy
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
