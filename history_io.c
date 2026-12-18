#include "shell.h"

/**
 * hist_path - builds the history file path
 *
 * Return: allocated path or NULL
 */
static char *hist_path(void)
{
	char *home;
	size_t len;
	char *path;

	home = env_get("HOME");
	if (!home || !*home)
		return (NULL);
	len = _strlen(home) + _strlen(HIST_FILE) + 2;
	path = malloc(len);
	if (!path)
		return (NULL);
	path[0] = '\0';
	strcat(path, home);
	strcat(path, "/");
	strcat(path, HIST_FILE);
	return (path);
}

/**
 * history_init - counts previous history lines to set numbering
 */
void history_init(void)
{
	char *path;
	char buf[1024];
	ssize_t n;
	size_t count = 0;
	char last = '\0';
	int fd;

	g_hist_start = 0;
	path = hist_path();
	if (!path)
		return;
	fd = open(path, O_RDONLY);
	free(path);
	if (fd == -1)
		return;
	while ((n = read(fd, buf, sizeof(buf))) > 0)
	{
		ssize_t i = 0;

		while (i < n)
		{
			if (buf[i] == '\n')
				count++;
			last = buf[i];
			i++;
		}
	}
	if (last != '\0' && last != '\n')
		count++;
	close(fd);
	g_hist_start = (int)(count % HIST_MAX);
}

/**
 * history_write - appends the history to the history file
 */
void history_write(void)
{
	char *path;
	hist_t *node;
	int fd;

	path = hist_path();
	if (!path)
		return;
	fd = open(path, O_CREAT | O_WRONLY | O_APPEND, 0644);
	free(path);
	if (fd == -1)
		return;
	node = g_hist_head;
	while (node)
	{
		_write_fd(fd, node->line);
		_write_fd(fd, "\n");
		node = node->next;
	}
	close(fd);
}
