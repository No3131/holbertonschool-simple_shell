#include "shell.h"

/**
 * execute_segment - tokenizes and executes one simple command
 * @cmd: raw command text
 *
 * Return: command status
 */
int execute_segment(const char *cmd)
{
	char **argv;
	int argc = 0;
	int *quoted = NULL;

	argv = tokenize(cmd, &argc, &quoted);
	if (!argv)
		return (g_status);
	expand_aliases(&argv, &argc, &quoted);
	if (argc > 0)
		execute_command(argv, argc);
	free_tokens(argv, argc, quoted);
	return (g_status);
}

/**
 * execute_command - runs a builtin or an external command
 * @argv: argument vector
 * @argc: argument count
 *
 * Return: command status
 */
int execute_command(char **argv, int argc)
{
	int status;

	if (!argv || !argv[0])
		return (g_status);
	status = run_builtin(argc, argv);
	if (status != -1)
	{
		g_status = status;
		return (status);
	}
	return (exec_external(argv));
}

/**
 * wait_status - waits for a child and converts its status
 * @pid: child process id
 *
 * Return: exit status of the child
 */
static int wait_status(pid_t pid)
{
	int wstatus = 0;

	while (waitpid(pid, &wstatus, 0) == -1)
	{
		if (errno != EINTR)
			return (1);
	}
	if (WIFEXITED(wstatus))
		return (WEXITSTATUS(wstatus));
	if (WIFSIGNALED(wstatus))
		return (128 + WTERMSIG(wstatus));
	return (1);
}

/**
 * exec_external - executes an external program
 * @argv: argument vector
 *
 * Return: exit status of the command
 */
int exec_external(char **argv)
{
	char *path;
	int err = 0;
	int exec_errno;
	pid_t pid;

	path = resolve_path(argv[0], &err);
	if (!path)
	{
		print_error(argv[0],
			    err == 126 ? "Permission denied" : "not found");
		g_status = err;
		return (err);
	}
	pid = fork();
	if (pid == -1)
	{
		free(path);
		g_status = 1;
		return (1);
	}
	if (pid == 0)
	{
		execve(path, argv, g_env);
		exec_errno = errno;
		print_error(argv[0],
			    exec_errno == EACCES ? "Permission denied" :
			    "not found");
		_exit(exec_errno == EACCES ? 126 : 127);
	}
	free(path);
	g_status = wait_status(pid);
	return (g_status);
}

/**
 * execute_line - executes all commands of one input line
 * @line: input line
 *
 * Return: last command status
 */
int execute_line(const char *line)
{
	segment_t *segs;
	size_t count = 0;
	size_t i = 0;
	int run;

	segs = split_segments(line, &count);
	if (!segs)
		return (g_status);
	while (i < count)
	{
		if (g_exit_flag)
			break;
		run = 1;
		if (i > 0)
		{
			if (segs[i - 1].op == OP_AND && g_status != 0)
				run = 0;
			else if (segs[i - 1].op == OP_OR && g_status == 0)
				run = 0;
		}
		if (run)
			execute_segment(segs[i].cmd);
		i++;
	}
	free_segments(segs, count);
	return (g_status);
}
