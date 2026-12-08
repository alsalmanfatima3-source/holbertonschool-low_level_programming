#include <stdlib.h>
#include <string.h>
#include "session.h"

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

int session_set_data(session_t *s, const unsigned char *data,
		     size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	tmp = (unsigned char *)realloc(s->data, data_len);
	s->data = tmp;

	if (!s->data)
	{
		s->data_len = 0;
		return (0);
	}

	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return (1);
}

void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
