#include "shell.h"

/**
 * make_entry - builds a NAME=VALUE string
 * @name: variable name
 * @value: variable value
 *
 * Return: allocated entry or NULL
 */
static char *make_entry(const char *name, const char *value)
{
	size_t nlen = _strlen(name);
	size_t vlen = _strlen(value);
	char *entry = malloc(nlen + vlen + 2);

	if (!entry)
		return (NULL);
	memcpy(entry, name, nlen);
	entry[nlen] = '=';
	memcpy(entry + nlen + 1, value, vlen);
	entry[nlen + 1 + vlen] = '\0';
	return (entry);
}

/**
 * replace_env - replaces an existing environment entry
 * @entry: new entry
 * @name: variable name
 * @nlen: name length
 *
 * Return: 1 if replaced, 0 if not found
 */
static int replace_env(char *entry, const char *name, size_t nlen)
{
	size_t i = 0;

	while (g_env && g_env[i])
	{
		if (strncmp(g_env[i], name, nlen) == 0 &&
		    g_env[i][nlen] == '=')
		{
			free(g_env[i]);
			g_env[i] = entry;
			return (1);
		}
		i++;
	}
	return (0);
}

/**
 * append_env - appends an environment entry
 * @entry: new entry
 *
 * Return: 0 on success, -1 on failure
 */
static int append_env(char *entry)
{
	size_t i = 0;
	char **new_env;

	while (g_env && g_env[i])
		i++;
	new_env = malloc(sizeof(char *) * (i + 2));
	if (!new_env)
		return (-1);
	i = 0;
	while (g_env && g_env[i])
	{
		new_env[i] = g_env[i];
		i++;
	}
	new_env[i] = entry;
	new_env[i + 1] = NULL;
	free(g_env);
	g_env = new_env;
	return (0);
}

/**
 * env_set - creates or updates an environment variable
 * @name: variable name
 * @value: variable value
 *
 * Return: 0 on success, -1 on failure
 */
int env_set(const char *name, const char *value)
{
	char *entry;
	size_t nlen;

	if (!name || !value || !*name || strchr(name, '='))
		return (-1);
	entry = make_entry(name, value);
	if (!entry)
		return (-1);
	nlen = _strlen(name);
	if (replace_env(entry, name, nlen))
		return (0);
	if (append_env(entry) == -1)
	{
		free(entry);
		return (-1);
	}
	return (0);
}

/**
 * env_unset - removes an environment variable
 * @name: variable name
 *
 * Return: 0 if removed, -1 if not found
 */
int env_unset(const char *name)
{
	size_t i = 0;
	size_t j;
	size_t nlen;

	if (!g_env || !name || !*name || strchr(name, '='))
		return (-1);
	nlen = _strlen(name);
	while (g_env[i])
	{
		if (strncmp(g_env[i], name, nlen) == 0 &&
		    g_env[i][nlen] == '=')
		{
			free(g_env[i]);
			j = i;
			while (g_env[j])
			{
				g_env[j] = g_env[j + 1];
				j++;
			}
			return (0);
		}
		i++;
	}
	return (-1);
}
