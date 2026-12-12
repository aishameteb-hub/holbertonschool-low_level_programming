#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t len;

	if (!id || (!data && data_len > 0))
		return NULL;

	s = calloc(1, sizeof(*s));
	if (!s)
		return NULL;

	len = strlen(id);
	s->id = malloc(len + 1);
	if (!s->id)
		goto err;
	memcpy(s->id, id, len + 1);

	s->uid = uid;

	if (data_len > 0) {
		s->data = malloc(data_len);
		if (!s->data)
			goto err;
		memcpy(s->data, data, data_len);
	}
	s->data_len = data_len;

	return s;

err:
	free(s->id);
	free(s->data);
	free(s);
	return NULL;
}
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	tmp = realloc(s->data, data_len);
if (!tmp)
	return 0;          /* s->data و s->data_len كما كانا */

s->data = tmp;
memcpy(s->data, data, data_len);
s->data_len = data_len;
    return 1;

	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);

	free(s->data);
	free(s);
}
