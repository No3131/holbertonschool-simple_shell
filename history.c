#include "shell.h"

/**
 * is_blank - checks if a line contains only blanks
 * @s: line to test
 *
 * Return: 1 if blank, 0 otherwise
 */
static int is_blank(const char *s)
{
	size_t i = 0;

	while (s && s[i])
	{
		if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n' &&
		    s[i] != '\r')
			return (0);
		i++;
	}
	return (1);
}

/**
 * history_add - appends a command to the history list
 * @line: command line
 */
void history_add(const char *line)
{
	hist_t *node;

	if (!line || is_blank(line))
		return;
	node = malloc(sizeof(hist_t));
	if (!node)
		return;
	node->line = _strdup(line);
	node->next = NULL;
	if (!node->line)
	{
		free(node);
		return;
	}
	if (!g_hist_head)
		g_hist_head = node;
	else
		g_hist_tail->next = node;
	g_hist_tail = node;
}

/**
 * history_builtin - displays the history list
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 1 on invalid usage
 */
int history_builtin(int argc, char **argv)
{
	hist_t *node;
	char num[32];
	int number;

	(void)argv;
	if (argc > 1)
	{
		print_error("history", "No args allowed");
		return (1);
	}
	number = g_hist_start;
	node = g_hist_head;
	while (node)
	{
		_write_fd(1, int_to_str(number, num));
		_write_fd(1, ": ");
		_write_fd(1, node->line);
		_write_fd(1, "\n");
		number++;
		node = node->next;
	}
	return (0);
}

/**
 * history_free - frees the history list
 */
void history_free(void)
{
	hist_t *node;
	hist_t *next;

	node = g_hist_head;
	while (node)
	{
		next = node->next;
		free(node->line);
		free(node);
		node = next;
	}
	g_hist_head = NULL;
	g_hist_tail = NULL;
}
