#include "shell.h"

static char g_buffer[READ_SIZE];
static size_t g_pos;
static size_t g_len;

/**
 * grow_line - grows the heap line buffer
 * @line: current buffer
 * @cap: current capacity
 *
 * Return: new buffer or NULL
 */
static char *grow_line(char *line, size_t *cap)
{
	size_t new_cap = *cap * 2;
	char *new_line;
	size_t i = 0;

	new_line = malloc(new_cap);
	if (!new_line)
		return (NULL);
	while (i < *cap)
	{
		new_line[i] = line[i];
		i++;
	}
	free(line);
	*cap = new_cap;
	return (new_line);
}

/**
 * refill - reads a chunk into the static buffer
 * @fd: file descriptor
 *
 * Return: 1 on data, 0 on EOF, -1 on error or interrupt
 */
static int refill(int fd)
{
	ssize_t n;

	while ((n = read(fd, g_buffer, READ_SIZE)) == -1)
	{
		if (errno == EINTR && g_sigint)
			return (-1);
		if (errno != EINTR)
			return (-1);
	}
	if (n == 0)
		return (0);
	g_pos = 0;
	g_len = (size_t)n;
	return (1);
}

/**
 * read_line - reads a line from a file descriptor
 * @fd: file descriptor
 *
 * Return: allocated line without newline, or NULL on EOF/error
 */
char *read_line(int fd)
{
	char *line = malloc(128);
	size_t cap = 128;
	size_t llen = 0;

	if (!line)
		return (NULL);
	while (1)
	{
		if (g_pos >= g_len)
		{
			if (refill(fd) <= 0)
			{
				if (llen == 0)
				{
					free(line);
					return (NULL);
				}
				line[llen] = '\0';
				return (line);
			}
		}
		if (llen + 1 >= cap)
		{
			line = grow_line(line, &cap);
			if (!line)
				return (NULL);
		}
		if (g_buffer[g_pos] == '\n')
		{
			g_pos++;
			line[llen] = '\0';
			return (line);
		}
		line[llen++] = g_buffer[g_pos++];
	}
}
