#include "shell.h"

/**
 * join_path - joins a directory and a command name
 * @dir: directory
 * @cmd: command name
 *
 * Return: allocated path or NULL
 */
static char *join_path(const char *dir, const char *cmd)
{
	size_t dlen;
	size_t clen;
	char *path;

	if (!dir || !*dir)
		dir = ".";
	dlen = _strlen(dir);
	clen = _strlen(cmd);
	path = malloc(dlen + clen + 2);
	if (!path)
		return (NULL);
	memcpy(path, dir, dlen);
	path[dlen] = '/';
	memcpy(path + dlen + 1, cmd, clen + 1);
	return (path);
}

/**
 * next_dir - copies one PATH element
 * @start: start of the element
 * @len: length of the element
 *
 * Return: allocated directory or NULL when empty
 */
static char *next_dir(const char *start, size_t len)
{
	char *dir;

	if (len == 0)
		return (NULL);
	dir = malloc(len + 1);
	if (!dir)
		return (NULL);
	memcpy(dir, start, len);
	dir[len] = '\0';
	return (dir);
}

/**
 * find_in_path - searches PATH for an executable
 * @path_env: value of PATH
 * @cmd: command name
 * @err: receives 0, 126 or 127
 *
 * Return: allocated path or NULL
 */
static char *find_in_path(const char *path_env, const char *cmd, int *err)
{
	struct stat st;
	char *candidate;
	char *dir;
	const char *start = path_env;
	const char *colon;
	size_t len;
	int found = 0;

	while (1)
	{
		colon = strchr(start, ':');
		len = colon ? (size_t)(colon - start) : _strlen(start);
		dir = next_dir(start, len);
		candidate = join_path(dir, cmd);
		free(dir);
		if (candidate && stat(candidate, &st) == 0)
		{
			if (!S_ISDIR(st.st_mode) && access(candidate, X_OK) == 0)
			{
				*err = 0;
				return (candidate);
			}
			found = 1;
		}
		free(candidate);
		if (!colon)
			break;
		start = colon + 1;
	}
	*err = found ? 126 : 127;
	return (NULL);
}

/**
 * resolve_path - finds the executable for a command
 * @cmd: command name
 * @err: receives 0, 126 or 127
 *
 * Return: allocated executable path or NULL
 */
char *resolve_path(const char *cmd, int *err)
{
	struct stat st;
	char *path_env;

	*err = 127;
	if (!cmd || !*cmd)
		return (NULL);
	if (strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0 && !S_ISDIR(st.st_mode) &&
		    access(cmd, X_OK) == 0)
			return (_strdup(cmd));
		if (stat(cmd, &st) == 0)
			*err = 126;
		return (NULL);
	}
	path_env = env_get("PATH");
	if (!path_env || !*path_env)
		return (NULL);
	return (find_in_path(path_env, cmd, err));
}
