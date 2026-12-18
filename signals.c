#include "shell.h"

/**
 * sigint_handler - handles Ctrl+C without exiting the shell
 * @sig: signal number
 */
void sigint_handler(int sig)
{
	(void)sig;
	g_sigint = 1;
	write(1, "\n", 1);
	if (g_interactive && g_waiting)
	{
		write(1, PROMPT, _strlen(PROMPT));
		g_prompt_printed = 1;
	}
}
