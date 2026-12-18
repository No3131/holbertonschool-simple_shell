#include "shell.h"

/**
 * print_alias - prints one alias in name='value' form
 * @a: alias node
 */
void print_alias(alias_t *a)
{
	_write_fd(1, a->name);
	_write_fd(1, "='");
	_write_fd(1, a->value);
	_write_fd(1, "'\n");
}

/**
 * alias_find - finds an alias by name
 * @name: alias name
 *
 * Return: alias node or NULL
 */
alias_t *alias_find(const char *name)
{
	alias_t *a;

	a = g_alias;
	while (a)
	{
		if (_strcmp(a->name, name) == 0)
			return (a);
		a = a->next;
	}
	return (NULL);
}

/**
 * alias_set - creates or updates an alias
 * @name: alias name
 * @value: alias expansion
 *
 * Return: 0 on success, -1 on failure
 */
int alias_set(const char *name, const char *value)
{
	alias_t *a;
	alias_t *last;
	char *dup;

	if (!name || !*name)
		return (-1);
	a = alias_find(name);
	if (a)
	{
		dup = _strdup(value);
		if (!dup)
			return (-1);
		free(a->value);
		a->value = dup;
		return (0);
	}
	a = malloc(sizeof(alias_t));
	if (!a)
		return (-1);
	a->name = _strdup(name);
	a->value = _strdup(value);
	a->next = NULL;
	if (!a->name || !a->value)
	{
		free(a->name);
		free(a->value);
		free(a);
		return (-1);
	}
	if (!g_alias)
		g_alias = a;
	else
	{
		last = g_alias;
		while (last->next)
			last = last->next;
		last->next = a;
	}
	return (0);
}

/**
 * alias_free - frees all aliases
 */
void alias_free(void)
{
	alias_t *a;
	alias_t *next;

	a = g_alias;
	while (a)
	{
		next = a->next;
		free(a->name);
		free(a->value);
		free(a);
		a = next;
	}
	g_alias = NULL;
}
