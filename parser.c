#include "shell.h"

/**
 * add_segment - creates and appends a segment
 * @segs: segment array
 * @n: segment count
 * @line: input line
 * @start: start offset
 * @end: end offset
 * @op: operator following the segment
 */
static void add_segment(segment_t *segs, size_t *n, const char *line,
			size_t start, size_t end, int op)
{
	char *seg = seg_make(line, start, end);

	if (!seg)
		return;
	segs[*n].cmd = seg;
	segs[*n].op = op;
	(*n)++;
}

/**
 * operator_len - recognizes an operator at a position
 * @line: input line
 * @i: current offset
 * @op: receives the operator
 *
 * Return: operator length, or 0
 */
static size_t operator_len(const char *line, size_t i, int *op)
{
	if (line[i] == ';')
	{
		*op = OP_SEMI;
		return (1);
	}
	if (line[i] == '&' && line[i + 1] == '&')
	{
		*op = OP_AND;
		return (2);
	}
	if (line[i] == '|' && line[i + 1] == '|')
	{
		*op = OP_OR;
		return (2);
	}
	return (0);
}

/**
 * step_operator - handles an operator if one is present
 * @segs: segment array
 * @n: segment count
 * @line: input line
 * @i: current offset
 * @start: current segment start
 * @in_word: word state
 *
 * Return: 1 if an operator was handled, 0 otherwise
 */
static int step_operator(segment_t *segs, size_t *n, const char *line,
			 size_t *i, size_t *start, int *in_word)
{
	int op;
	size_t len;

	len = operator_len(line, *i, &op);
	if (!len)
		return (0);
	add_segment(segs, n, line, *start, *i, op);
	*i += len;
	*start = *i;
	*in_word = 0;
	return (1);
}

/**
 * split_segments - splits a line on ;, && and ||
 * @line: input line
 * @count: number of produced segments
 *
 * Return: allocated segment array or NULL
 */
segment_t *split_segments(const char *line, size_t *count)
{
	segment_t *segs;
	size_t n = 0;
	size_t i = 0;
	size_t start = 0;
	int in_word = 0;
	char c;

	segs = malloc(sizeof(segment_t) * (_strlen(line) + 2));
	if (!segs)
		return (NULL);
	while (line[i])
	{
		c = line[i];
		if (c == '\\' && line[i + 1])
		{
			in_word = 1;
			i += 2;
		}
		else if (c == '\'' || c == '"')
		{
			in_word = 1;
			i = seg_quote_end(line, i, c);
		}
		else if (c == '#' && !in_word)
			break;
		else if (!step_operator(segs, &n, line, &i, &start, &in_word))
		{
			in_word = (seg_is_space(c) ? 0 : 1);
			i++;
		}
	}
	add_segment(segs, &n, line, start, i, OP_NONE);
	*count = n;
	return (segs);
}

/**
 * free_segments - frees a segment array
 * @segs: segment array
 * @count: number of segments
 */
void free_segments(segment_t *segs, size_t count)
{
	size_t i = 0;

	if (!segs)
		return;
	while (i < count)
	{
		free(segs[i].cmd);
		i++;
	}
	free(segs);
}
