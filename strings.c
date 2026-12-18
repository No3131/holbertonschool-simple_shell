#include "shell.h"

/**
 * _strlen - returns the length of a string
 * @s: string to measure
 *
 * Return: length of s
 */
size_t _strlen(const char *s)
{
	size_t i = 0;

	while (s && s[i])
		i++;
	return (i);
}

/**
 * _strdup - duplicates a string with malloc
 * @s: string to duplicate
 *
 * Return: new string, or NULL on error
 */
char *_strdup(const char *s)
{
	char *copy;
	size_t i = 0;
	size_t len;

	if (!s)
		return (NULL);
	len = _strlen(s);
	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	while (i < len)
	{
		copy[i] = s[i];
		i++;
	}
	copy[len] = '\0';
	return (copy);
}

/**
 * _strcmp - compares two strings
 * @a: first string
 * @b: second string
 *
 * Return: difference between the first differing characters
 */
int _strcmp(const char *a, const char *b)
{
	size_t i = 0;

	while (a[i] && a[i] == b[i])
		i++;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

/**
 * int_to_str - converts a non-negative integer to a string
 * @n: integer to convert
 * @buf: destination buffer of at least 32 bytes
 *
 * Return: buf
 */
char *int_to_str(int n, char *buf)
{
	char tmp[32];
	int i = 0;
	int j = 0;
	unsigned int value;

	if (n < 0)
		value = (unsigned int)(-n);
	else
		value = (unsigned int)n;
	if (value == 0)
		tmp[i++] = '0';
	while (value > 0)
	{
		tmp[i++] = (char)('0' + value % 10);
		value /= 10;
	}
	if (n < 0)
		buf[j++] = '-';
	while (i > 0)
		buf[j++] = tmp[--i];
	buf[j] = '\0';
	return (buf);
}
