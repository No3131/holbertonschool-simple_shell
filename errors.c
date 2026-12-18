#include "shell.h"

/**
 * _write_fd - writes a string to a file descriptor
 * @fd: file descriptor
 * @s: string to write
 */
void _write_fd(int fd, const char *s)
{
	size_t len;

	if (!s)
		return;
	len = _strlen(s);
	while (len > 0)
	{
		ssize_t n = write(fd, s, len);

		if (n <= 0)
			return;
		s += n;
		len -= n;
	}
}

/**
 * print_error - prints a shell error with program name and line number
 * @name: command or builtin name
 * @msg: message text
 */
void print_error(const char *name, const char *msg)
{
	char num[32];

	_write_fd(2, g_err_prog);
	_write_fd(2, ": ");
	_write_fd(2, int_to_str(g_line, num));
	_write_fd(2, ": ");
	_write_fd(2, name);
	_write_fd(2, ": ");
	_write_fd(2, msg);
	_write_fd(2, "\n");
}

/**
 * print_open_error - prints an error when a script file cannot be opened
 * @prog: program name used as prefix
 * @file: file name
 * @reason: error reason
 */
void print_open_error(const char *prog, const char *file, const char *reason)
{
	_write_fd(2, prog);
	_write_fd(2, ": 0: cannot open ");
	_write_fd(2, file);
	_write_fd(2, ": ");
	_write_fd(2, reason);
	_write_fd(2, "\n");
}

/**
 * print_bad_number - prints the exit illegal number error
 * @arg: invalid exit argument
 */
void print_bad_number(const char *arg)
{
	char num[32];

	_write_fd(2, g_err_prog);
	_write_fd(2, ": ");
	_write_fd(2, int_to_str(g_line, num));
	_write_fd(2, ": exit: Illegal number: ");
	_write_fd(2, arg);
	_write_fd(2, "\n");
}
