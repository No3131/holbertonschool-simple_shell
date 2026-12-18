#include "shell.h"

/**
 * scan_char - processes one character of a command
 * @st: tokenizer state
 * @line: command text
 * @i: current offset
 */
static void scan_char(scan_t *st, const char *line, size_t *i)
{
	char c = line[*i];

	if (c == '\'')
		handle_single(st, line, i);
	else if (c == '"')
		handle_double(st, line, i);
	else if (c == '\\')
	{
		if (line[*i + 1])
		{
			scan_append(st, &line[*i + 1], 1);
			*i += 2;
		}
		else
			(*i)++;
		st->word_quoted = 1;
	}
	else if (c == '$')
		handle_dollar(st, line, i, 0);
	else if (c == ' ' || c == '\t')
	{
		scan_emit(st);
		(*i)++;
	}
	else
	{
		scan_append(st, &line[*i], 1);
		(*i)++;
	}
}

/**
 * tokenize - parses one simple command into words
 * @line: command text
 * @argc: receives the number of words
 * @quoted: receives quoted flags
 *
 * Return: allocated token array or NULL
 */
char **tokenize(const char *line, int *argc, int **quoted)
{
	scan_t st;
	size_t i = 0;
	size_t cap = _strlen(line) + 8192;

	st.tokens = malloc(sizeof(char *) * cap);
	st.quoted = malloc(sizeof(int) * cap);
	st.count = 0;
	st.wlen = 0;
	st.has_content = 0;
	st.word_quoted = 0;
	st.word[0] = '\0';
	if (!st.tokens || !st.quoted)
	{
		free(st.tokens);
		free(st.quoted);
		return (NULL);
	}
	while (line[i])
		scan_char(&st, line, &i);
	scan_emit(&st);
	st.tokens[st.count] = NULL;
	*argc = st.count;
	*quoted = st.quoted;
	return (st.tokens);
}

/**
 * free_tokens - frees a token array
 * @tokens: token array
 * @argc: number of tokens
 * @quoted: quoted flags array
 */
void free_tokens(char **tokens, int argc, int *quoted)
{
	int i = 0;

	if (tokens)
	{
		while (i < argc)
		{
			free(tokens[i]);
			i++;
		}
		free(tokens);
	}
	free(quoted);
}
