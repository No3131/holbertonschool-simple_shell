#include "shell.h"

/**
 * seg_is_space - checks for a shell blank
 * @c: character to test
 *
 * Return: 1 if blank, 0 otherwise
 */
int seg_is_space(char c)
{
	return (c == ' ' || c == '\t');
}

/**
 * seg_make - copies a trimmed command segment
 * @line: full input line
 * @start: start offset
 * @end: end offset
 *
 * Return: allocated segment or NULL when empty
 */
char *seg_make(const char *line, size_t start, size_t end)
{
	size_t len;
	size_t i = 0;
	char *seg;

	while (start < end && seg_is_space(line[start]))
		start++;
	while (end > start && seg_is_space(line[end - 1]))
		end--;
	if (start == end)
		return (NULL);
	len = end - start;
	seg = malloc(len + 1);
	if (!seg)
		return (NULL);
	while (i < len)
	{
		seg[i] = line[start + i];
		i++;
	}
	seg[len] = '\0';
	return (seg);
}

/**
 * seg_quote_end - finds the end of a quoted section
 * @line: input line
 * @i: offset of the opening quote
 * @q: quote character
 *
 * Return: offset after the closing quote
 */
size_t seg_quote_end(const char *line, size_t i, char q)
{
	i++;
	while (line[i] && line[i] != q)
	{
		if (q == '"' && line[i] == '\\' && line[i + 1])
			i += 2;
		else
			i++;
	}
	if (line[i])
		i++;
	return (i);
}
