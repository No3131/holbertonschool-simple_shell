#include "shell.h"

/**
 * env_print - prints the current environment
 */
void env_print(void)
{
	size_t i = 0;

	while (g_env && g_env[i])
	{
		_write_fd(1, g_env[i]);
		_write_fd(1, "\n");
		i++;
	}
}
