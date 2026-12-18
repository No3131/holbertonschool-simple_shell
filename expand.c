#include "shell.h"

/**
 * is_name_start - checks the first character of a variable name
 * @c: character to test
 *
 * Return: 1 if valid, 0 otherwise
 */
static int is_name_start(char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
		c == '_');
}

/**
 * is_name_char - checks a character of a variable name
 * @c: character to test
 *
 * Return: 1 if valid, 0 otherwise
 */
static int is_name_char(char c)
{
	return (is_name_start(c) || (c >= '0' && c <= '9'));
}

/**
 * expand_dollar - expands one dollar expression
 * @s: pointer to the dollar character
 * @adv: receives the number of consumed characters
 *
 * Return: pointer to the replacement text
 */
char *expand_dollar(const char *s, size_t *adv)
{
	static char numbuf[32];
	const char *p;
	char *val;
	size_t n;

	if (s[1] == '?')
	{
		*adv = 2;
		return (int_to_str(g_status, numbuf));
	}
	if (s[1] == '$')
	{
		*adv = 2;
		return (int_to_str((int)getpid(), numbuf));
	}
	if (s[1] == '{')
	{
		p = s + 2;
		while (*p && *p != '}')
			p++;
		if (*p == '}')
		{
			n = (size_t)(p - (s + 2));
			*adv = (size_t)(p - s) + 1;
			val = env_get_n(s + 2, n);
			return (val ? val : "");
		}
	}
	if (is_name_start(s[1]))
	{
		p = s + 1;
		while (is_name_char(*p))
			p++;
		n = (size_t)(p - (s + 1));
		*adv = 1 + n;
		val = env_get_n(s + 1, n);
		return (val ? val : "");
	}
	*adv = 1;
	return ("$");
}

/**
 * handle_dollar - scans and expands a dollar expression
 * @st: tokenizer state
 * @line: input line
 * @i: current input offset
 * @quoted: non-zero inside double quotes
 */
void handle_dollar(scan_t *st, const char *line, size_t *i, int quoted)
{
	size_t adv = 0;
	char *val;

	val = expand_dollar(line + *i, &adv);
	scan_expand(st, val, quoted);
	*i += adv;
}
