#include "shell.h"

/**
 * cd_error - prints a cd error
 * @dest: destination that could not be reached
 */
static void cd_error(const char *dest)
{
	size_t len = _strlen("can't cd to ") + _strlen(dest) + 1;
	char *msg = malloc(len);

	if (!msg)
		return;
	msg[0] = '\0';
	strcat(msg, "can't cd to ");
	strcat(msg, dest);
	print_error("cd", msg);
	free(msg);
}

/**
 * get_dest - determines the directory for cd
 * @argc: argument count
 * @argv: argument vector
 * @print: set when cd - must print the new directory
 *
 * Return: destination string
 */
static const char *get_dest(int argc, char **argv, int *print)
{
	char *envvar;

	if (argc > 1)
	{
		if (_strcmp(argv[1], "-") == 0)
		{
			*print = 1;
			envvar = env_get("OLDPWD");
			return ((envvar && *envvar) ? envvar : ".");
		}
		return (argv[1]);
	}
	envvar = env_get("HOME");
	return ((envvar && *envvar) ? envvar : ".");
}

/**
 * update_pwd - changes directory and updates PWD and OLDPWD
 * @dest: destination directory
 * @print: non-zero to print the new directory
 *
 * Return: 0 on success, 2 on failure
 */
static int update_pwd(const char *dest, int print)
{
	char oldbuf[PATH_MAX];
	char newbuf[PATH_MAX];
	char *oldpwd;

	oldpwd = env_get("PWD");
	if (!oldpwd || !*oldpwd)
	{
		if (!getcwd(oldbuf, sizeof(oldbuf)))
		{
			oldbuf[0] = '.';
			oldbuf[1] = '\0';
		}
		oldpwd = oldbuf;
	}
	if (chdir(dest) == -1)
	{
		cd_error(dest);
		return (2);
	}
	if (!getcwd(newbuf, sizeof(newbuf)))
	{
		newbuf[0] = '.';
		newbuf[1] = '\0';
	}
	env_set("OLDPWD", oldpwd);
	env_set("PWD", newbuf);
	if (print)
	{
		_write_fd(1, newbuf);
		_write_fd(1, "\n");
	}
	return (0);
}

/**
 * builtin_cd - changes the current directory
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 2 on failure
 */
int builtin_cd(int argc, char **argv)
{
	const char *dest;
	int print = 0;

	dest = get_dest(argc, argv, &print);
	return (update_pwd(dest, print));
}
