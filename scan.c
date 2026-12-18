#include "shell.h"

/**
 * scan_emit - finishes the current word token
 * @st: tokenizer state
 */
void scan_emit(scan_t *st)
{
	char *copy;

	if (st->has_content)
	{
		st->word[st->wlen] = '\0';
		copy = _strdup(st->word);
		if (copy)
		{
			st->tokens[st->count] = copy;
			st->quoted[st->count] = st->word_quoted;
			st->count++;
		}
	}
	st->wlen = 0;
	st->has_content = 0;
	st->word_quoted = 0;
	st->word[0] = '\0';
}

/**
 * scan_append - appends bytes to the current word
 * @st: tokenizer state
 * @s: source bytes
 * @n: number of bytes
 *
 * Return: always 0
 */
int scan_append(scan_t *st, const char *s, size_t n)
{
	size_t i = 0;

	while (i < n && st->wlen + 1 < WORD_MAX)
	{
		st->word[st->wlen] = s[i];
		st->wlen++;
		i++;
	}
	if (n > 0)
		st->has_content = 1;
	return (0);
}

/**
 * scan_expand - adds an expanded value, splitting when unquoted
 * @st: tokenizer state
 * @value: expanded text
 * @quoted: non-zero when the expansion is inside double quotes
 */
void scan_expand(scan_t *st, const char *value, int quoted)
{
	size_t i = 0;

	if (!value)
		return;
	if (quoted)
	{
		scan_append(st, value, _strlen(value));
		return;
	}
	while (value[i])
	{
		if (value[i] == ' ' || value[i] == '\t' || value[i] == '\n')
			scan_emit(st);
		else
			scan_append(st, &value[i], 1);
		i++;
	}
}

/**
 * handle_single - scans a single quoted section
 * @st: tokenizer state
 * @line: input line
 * @i: current input offset
 */
void handle_single(scan_t *st, const char *line, size_t *i)
{
	size_t j = *i + 1;

	st->word_quoted = 1;
	st->has_content = 1;
	while (line[j] && line[j] != '\'')
	{
		scan_append(st, &line[j], 1);
		j++;
	}
	if (line[j] == '\'')
		j++;
	*i = j;
}

/**
 * handle_double - scans a double quoted section
 * @st: tokenizer state
 * @line: input line
 * @i: current input offset
 */
void handle_double(scan_t *st, const char *line, size_t *i)
{
	size_t j = *i + 1;
	size_t adv;
	char *val;

	st->word_quoted = 1;
	st->has_content = 1;
	while (line[j] && line[j] != '"')
	{
		if (line[j] == '\\' && line[j + 1] &&
		    strchr("$`\"\\\n", line[j + 1]))
		{
			scan_append(st, &line[j + 1], 1);
			j += 2;
			continue;
		}
		if (line[j] == '$')
		{
			adv = 0;
			val = expand_dollar(line + j, &adv);
			scan_expand(st, val, 1);
			j += adv;
			continue;
		}
		scan_append(st, &line[j], 1);
		j++;
	}
	if (line[j] == '"')
		j++;
	*i = j;
}
