#include "shell.h"

/**
 * state_get - returns the shared shell state
 *
 * Return: pointer to the static state
 */
state_t *state_get(void)
{
	static state_t state;

	return (&state);
}
