#include "shell.h"

/**
 * env_bucket - computes dash's environment hash bucket
 * @entry: NAME=VALUE entry
 *
 * Return: bucket number
 */
static int env_bucket(const char *entry)
{
	unsigned int hash;
	const char *p = entry;

	hash = ((unsigned char)*p) << 4;
	while (*p && *p != '=')
		hash += (unsigned char)*p++;
	return ((int)(hash % 39));
}

/**
 * env_rank - returns the dash builtin insertion rank
 * @entry: NAME=VALUE entry
 *
 * Return: rank, or -1 for a non-builtin variable
 */
static int env_rank(const char *entry)
{
	static const char *const names[] = {
		"ATTY", "IFS", "MAIL", "MAILPATH", "PATH", "PS1",
		"PS2", "PS4", "OPTIND", "LINENO", "TERM", "HISTSIZE", NULL
	};
	const char *eq = strchr(entry, '=');
	size_t len = eq ? (size_t)(eq - entry) : _strlen(entry);
	int i = 0;

	while (names[i])
	{
		if (_strlen(names[i]) == len &&
		    strncmp(names[i], entry, len) == 0)
			return (i);
		i++;
	}
	return (-1);
}

/**
 * env_before - compares two environment entries in dash order
 * @env: environment array
 * @a: first original index
 * @b: second original index
 *
 * Return: 1 if a comes before b, 0 otherwise
 */
static int env_before(char **env, int a, int b)
{
	int ba = env_bucket(env[a]);
	int bb = env_bucket(env[b]);
	int ra, rb;

	if (ba != bb)
		return (ba < bb);
	ra = env_rank(env[a]);
	rb = env_rank(env[b]);
	if (ra >= 0 && rb >= 0)
		return (ra < rb);
	if (ra >= 0)
		return (1);
	if (rb >= 0)
		return (0);
	return (a < b);
}

/**
 * env_sort_idx - sorts environment indexes in dash order
 * @idx: index array
 * @count: number of entries
 */
void env_sort_idx(int *idx, size_t count)
{
	size_t i = 1;
	size_t j;
	int tmp;

	while (i < count)
	{
		j = i;
		while (j > 0 && env_before(g_env, idx[j], idx[j - 1]))
		{
			tmp = idx[j];
			idx[j] = idx[j - 1];
			idx[j - 1] = tmp;
			j--;
		}
		i++;
	}
}

/**
 * env_sorted_copy - builds an ordered copy of the environment
 * @idx: sorted index array
 * @count: number of entries
 *
 * Return: new array or NULL
 */
char **env_sorted_copy(int *idx, size_t count)
{
	char **sorted;
	size_t i = 0;

	sorted = malloc(sizeof(char *) * (count + 1));
	if (!sorted)
		return (NULL);
	while (i < count)
	{
		sorted[i] = g_env[idx[i]];
		i++;
	}
	sorted[count] = NULL;
	return (sorted);
}
