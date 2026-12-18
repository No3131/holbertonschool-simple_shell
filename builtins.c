#include "shell.h"

/**
 * builtin_env - prints the current environment
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: always 0
 */
int builtin_env(int argc, char **argv)
{
	(void)argc;
	(void)argv;
	env_print();
	return (0);
}

/**
 * builtin_exit - exits the shell
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: exit code
 */
int builtin_exit(int argc, char **argv)
{
	int code = g_status;
	int i = 0;
	int value = 0;
	int valid = 1;

	if (argc > 1)
	{
		if (argv[1][0] == '+')
			i = 1;
		if (!argv[1][i])
			valid = 0;
		while (valid && argv[1][i])
		{
			if (argv[1][i] < '0' || argv[1][i] > '9')
			{
				valid = 0;
				break;
			}
			value = value * 10 + (argv[1][i] - '0');
			i++;
		}
		if (!valid)
		{
			print_bad_number(argv[1]);
			g_exit_flag = 1;
			g_exit_code = 2;
			g_status = 2;
			return (2);
		}
		code = value;
	}
	g_exit_flag = 1;
	g_exit_code = code & 255;
	g_status = g_exit_code;
	return (g_exit_code);
}

/**
 * builtin_setenv - sets or updates an environment variable
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 1 on failure
 */
int builtin_setenv(int argc, char **argv)
{
	if (argc != 3)
	{
		print_error("setenv", "Usage: setenv VARIABLE VALUE");
		return (1);
	}
	if (env_set(argv[1], argv[2]) == -1)
	{
		print_error("setenv", "Invalid variable name");
		return (1);
	}
	return (0);
}

/**
 * builtin_unsetenv - removes an environment variable
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 1 on failure
 */
int builtin_unsetenv(int argc, char **argv)
{
	if (argc != 2)
	{
		print_error("unsetenv", "Usage: unsetenv VARIABLE");
		return (1);
	}
	if (env_unset(argv[1]) == -1)
	{
		print_error("unsetenv", "Variable not found");
		return (1);
	}
	return (0);
}

/**
 * run_builtin - dispatches a builtin command
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: builtin status, or -1 when not a builtin
 */
int run_builtin(int argc, char **argv)
{
	if (_strcmp(argv[0], "exit") == 0)
		return (builtin_exit(argc, argv));
	if (_strcmp(argv[0], "env") == 0)
		return (builtin_env(argc, argv));
	if (_strcmp(argv[0], "setenv") == 0)
		return (builtin_setenv(argc, argv));
	if (_strcmp(argv[0], "unsetenv") == 0)
		return (builtin_unsetenv(argc, argv));
	if (_strcmp(argv[0], "cd") == 0)
		return (builtin_cd(argc, argv));
	if (_strcmp(argv[0], "alias") == 0)
		return (alias_builtin(argc, argv));
	if (_strcmp(argv[0], "help") == 0)
		return (help_builtin(argc, argv));
	if (_strcmp(argv[0], "history") == 0)
		return (history_builtin(argc, argv));
	return (-1);
}
