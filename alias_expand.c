#include "shell.h"

/**
 * merge_alias - builds a new argv with an expanded alias
 * @a: alias token array
 * @an: alias token count
 * @aq: alias quoted flags
 * @argv: old argv
 * @argc: old argc
 * @quoted: old quoted flags
 * @new_argc: receives the merged count
 * @new_quoted: receives merged quoted flags
 *
 * Return: merged argv or NULL
 */
static char **merge_alias(char **a, int an, int *aq, char **argv, int argc,
			  int *quoted, int *new_argc, int **new_quoted)
{
	char **comb;
	int *combq;
	int total = an + argc - 1;
	int k = 0;
	int i = 0;

	comb = malloc(sizeof(char *) * (total + 1));
	combq = malloc(sizeof(int) * (total + 1));
	if (!comb || !combq)
	{
		free(comb);
		free(combq);
		return (NULL);
	}
	while (i < an)
	{
		comb[k] = a[i];
		combq[k] = aq[i];
		k++;
		i++;
	}
	i = 1;
	while (i < argc)
	{
		comb[k] = argv[i];
		combq[k] = quoted[i];
		k++;
		i++;
	}
	comb[k] = NULL;
	free(argv[0]);
	free(argv);
	free(quoted);
	*new_argc = total;
	*new_quoted = combq;
	return (comb);
}

/**
 * expand_aliases - expands aliases at the start of a command
 * @argv_ptr: address of argv
 * @argc_ptr: address of argc
 * @quoted_ptr: address of quoted flags
 *
 * Return: always 0
 */
int expand_aliases(char ***argv_ptr, int *argc_ptr, int **quoted_ptr)
{
	char **argv = *argv_ptr;
	int argc = *argc_ptr;
	int *quoted = *quoted_ptr;
	char **a;
	int an;
	int *aq;
	alias_t *alias;
	int depth = 0;

	while (depth < 64 && argc > 0 && !quoted[0])
	{
		alias = alias_find(argv[0]);
		if (!alias)
			break;
		a = tokenize(alias->value, &an, &aq);
		if (!a)
			break;
		argv = merge_alias(a, an, aq, argv, argc, quoted, &argc, &quoted);
		if (!argv)
		{
			free_tokens(a, an, aq);
			break;
		}
		free(a);
		free(aq);
		depth++;
	}
	*argv_ptr = argv;
	*argc_ptr = argc;
	*quoted_ptr = quoted;
	return (0);
}
