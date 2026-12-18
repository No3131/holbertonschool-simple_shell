#include "shell.h"

/**
 * env_free - frees the copied environment
 */
void env_free(void)
{
	size_t i = 0;

	if (!g_env)
		return;
	while (g_env[i])
	{
		free(g_env[i]);
		i++;
	}
	free(g_env);
	g_env = NULL;
}

/**
 * env_get_n - gets the value of an environment variable by length
 * @name: variable name
 * @len: length of name
 *
 * Return: pointer to the value or NULL
 */
char *env_get_n(const char *name, size_t len)
{
	size_t i = 0;

	if (!g_env || !name)
		return (NULL);
	while (g_env[i])
	{
		if (strncmp(g_env[i], name, len) == 0 && g_env[i][len] == '=')
			return (g_env[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * env_get - gets the value of an environment variable
 * @name: variable name
 *
 * Return: pointer to the value or NULL
 */
char *env_get(const char *name)
{
	if (!name)
		return (NULL);
	return (env_get_n(name, _strlen(name)));
}
