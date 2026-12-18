#include "shell.h"

/**
 * setup_input - opens the input source
 * @ac: argument count
 * @av: argument vector
 *
 * Return: file descriptor, or -1 on failure
 */
static int setup_input(int ac, char **av)
{
	int fd;
	const char *reason;

	if (ac > 1)
	{
		fd = open(av[1], O_RDONLY);
		if (fd == -1)
		{
			if (errno == ENOENT)
				reason = "No such file";
			else if (errno == EACCES)
				reason = "Permission denied";
			else
				reason = "No such file";
			print_open_error(av[0], av[1], reason);
			return (-1);
		}
		g_err_prog = av[1];
		return (fd);
	}
	g_err_prog = av[0];
	return (STDIN_FILENO);
}

/**
 * run_loop - reads and executes commands
 * @fd: input file descriptor
 * @interactive: non-zero when stdin is a terminal
 */
static void run_loop(int fd, int interactive)
{
	char *line;

	g_interactive = interactive;
	while (1)
	{
		g_sigint = 0;
		g_waiting = 1;
		if (interactive && !g_prompt_printed)
			_write_fd(1, PROMPT);
		g_prompt_printed = 0;
		line = read_line(fd);
		g_waiting = 0;
		if (!line)
		{
			if (g_sigint)
			{
				g_sigint = 0;
				continue;
			}
			break;
		}
		g_sigint = 0;
		g_prompt_printed = 0;
		g_line++;
		history_add(line);
		execute_line(line);
		free(line);
		if (g_exit_flag)
			break;
	}
}

/**
 * shell_shutdown - frees shell resources
 * @fd: input file descriptor
 */
static void shell_shutdown(int fd)
{
	if (fd != STDIN_FILENO)
		close(fd);
	history_write();
	history_free();
	alias_free();
	env_free();
}

/**
 * main - entry point of the simple shell
 * @ac: argument count
 * @av: argument vector
 *
 * Return: exit status of the shell
 */
int main(int ac, char **av)
{
	int fd;
	int interactive;

	g_prog = av[0];
	g_err_prog = av[0];
	fd = setup_input(ac, av);
	if (fd == -1)
		return (2);
	if (env_init(environ) == -1)
	{
		if (fd != STDIN_FILENO)
			close(fd);
		return (1);
	}
	history_init();
	signal(SIGINT, sigint_handler);
	interactive = (fd == STDIN_FILENO && isatty(STDIN_FILENO));
	run_loop(fd, interactive);
	shell_shutdown(fd);
	if (g_exit_flag)
		return (g_exit_code);
	return (g_status);
}
