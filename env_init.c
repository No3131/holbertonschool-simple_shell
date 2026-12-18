#include "shell.h"

/**
 * copy_env - copies the inherited environment
 * @envp: environment array
 * @count: number of entries
 *
 * Return: 0 on success, -1 on failure
 */
static int copy_env(char **envp, size_t count)
{
	size_t i = 0;

	g_env = malloc(sizeof(char *) * (count + 1));
	if (!g_env)
		return (-1);
	while (i < count)
	{
		g_env[i] = _strdup(envp[i]);
		if (!g_env[i])
		{
			g_env[i] = NULL;
			env_free();
			return (-1);
		}
		i++;
	}
	g_env[count] = NULL;
	return (0);
}

/**
 * reorder_env - reorders the environment like dash
 * @count: number of entries
 *
 * Return: 0 on success, -1 on failure
 */
static int reorder_env(size_t count)
{
	int *idx;
	char **sorted;
	size_t i = 0;

	idx = malloc(sizeof(int) * count);
	if (!idx)
		return (-1);
	while (i < count)
	{
		idx[i] = (int)i;
		i++;
	}
	env_sort_idx(idx, count);
	sorted = env_sorted_copy(idx, count);
	free(idx);
	if (!sorted)
		return (-1);
	free(g_env);
	g_env = sorted;
	return (0);
}

/**
 * env_init - copies and orders the inherited environment
 * @envp: environment array from main
 *
 * Return: 0 on success, -1 on failure
 */
int env_init(char **envp)
{
	size_t count = 0;

	while (envp && envp[count])
		count++;
	if (copy_env(envp, count) == -1)
		return (-1);
	if (count > 1)
		reorder_env(count);
	return (0);
}
