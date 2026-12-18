#include "shell.h"

/**
 * apply_alias_arg - defines or displays one alias argument
 * @arg: alias argument
 *
 * Return: 0 on success, 1 on error
 */
static int apply_alias_arg(const char *arg)
{
	alias_t *a;
	char *eq;
	char *name;
	size_t len;

	eq = strchr(arg, '=');
	if (eq)
	{
		len = (size_t)(eq - arg);
		name = malloc(len + 1);
		if (!name)
			return (1);
		memcpy(name, arg, len);
		name[len] = '\0';
		if (alias_set(name, eq + 1) == -1)
		{
			free(name);
			return (1);
		}
		free(name);
		return (0);
	}
	a = alias_find(arg);
	if (!a)
	{
		print_error("alias", "not found");
		return (1);
	}
	print_alias(a);
	return (0);
}

/**
 * alias_builtin - implements the alias builtin
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 1 on error
 */
int alias_builtin(int argc, char **argv)
{
	alias_t *a;
	int i = 1;
	int status = 0;

	if (argc == 1)
	{
		for (a = g_alias; a; a = a->next)
			print_alias(a);
		return (0);
	}
	while (i < argc)
	{
		if (apply_alias_arg(argv[i]) == 1)
			status = 1;
		i++;
	}
	return (status);
}
