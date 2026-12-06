#include "hash_tables.h"
#include <stddef.h>

/**
 * key_index - calculates the index of a key
 * @key: key to hash
 * @size: size of the hash table array
 *
 * Return: index of the key in the array
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	if (key == NULL || size == 0)
		return (0);

	return (hash_djb2(key) % size);
}
