#include "shell.h"

static const char *const g_help_names[] = {
	"exit", "env", "setenv", "unsetenv",
	"cd", "alias", "help", "history", NULL
};

static const char *const g_help_texts[] = {
	"exit [STATUS]: Exit the shell.\n",
	"env: Print the current environment.\n",
	"setenv VARIABLE VALUE: Set an environment variable.\n",
	"unsetenv VARIABLE: Remove an environment variable.\n",
	"cd [DIRECTORY]: Change the working directory.\n",
	"alias [NAME[='VALUE'] ...]: Define or display aliases.\n",
	"help [BUILTIN]: Display help for a builtin.\n",
	"history: Display the command history.\n",
	NULL
};

/**
 * print_help - prints help for one builtin or all builtins
 * @name: builtin name, or NULL for all
 *
 * Return: 0 on success, 1 if name is unknown
 */
static int print_help(const char *name)
{
	int i = 0;

	if (!name)
	{
		while (g_help_texts[i])
		{
			_write_fd(1, g_help_texts[i]);
			i++;
		}
		return (0);
	}
	while (g_help_names[i])
	{
		if (_strcmp(g_help_names[i], name) == 0)
		{
			_write_fd(1, g_help_texts[i]);
			return (0);
		}
		i++;
	}
	print_error("help", "not found");
	return (1);
}

/**
 * help_builtin - implements the help builtin
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 1 if a name is unknown
 */
int help_builtin(int argc, char **argv)
{
	int i = 1;
	int status = 0;

	if (argc == 1)
		return (print_help(NULL));
	while (i < argc)
	{
		if (print_help(argv[i]) == 1)
			status = 1;
		i++;
	}
	return (status);
}
