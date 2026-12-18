#ifndef SHELL_H
#define SHELL_H

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <limits.h>

#define PROMPT "$ "
#define READ_SIZE 4096
#define WORD_MAX 8192
#define HIST_FILE ".simple_shell_history"
#define HIST_MAX 4096

#define OP_NONE 0
#define OP_SEMI 1
#define OP_AND 2
#define OP_OR 3

/**
 * struct alias_s - linked list of aliases
 * @name: alias name
 * @value: alias expansion
 * @next: next alias
 */
typedef struct alias_s
{
	char *name;
	char *value;
	struct alias_s *next;
} alias_t;

/**
 * struct hist_s - linked list of history entries
 * @line: command line without newline
 * @next: next history entry
 */
typedef struct hist_s
{
	char *line;
	struct hist_s *next;
} hist_t;

/**
 * struct segment_s - a simple command and the operator following it
 * @cmd: raw command text
 * @op: operator following the command
 */
typedef struct segment_s
{
	char *cmd;
	int op;
} segment_t;

/**
 * struct scan_s - tokenizer state
 * @tokens: output tokens
 * @quoted: output quoted flags
 * @count: number of tokens
 * @word: current word buffer
 * @wlen: current word length
 * @has_content: current word has literal or quoted content
 * @word_quoted: current word contains a quote or escape
 */
typedef struct scan_s
{
	char **tokens;
	int *quoted;
	int count;
	char word[WORD_MAX];
	size_t wlen;
	int has_content;
	int word_quoted;
} scan_t;

/**
 * struct state_s - shared shell state
 * @env: copied environment
 * @prog: program name
 * @err_prog: program name used in errors
 * @status: last command status
 * @line: current input line
 * @exit_flag: non-zero when the shell must exit
 * @exit_code: requested exit code
 * @alias: alias list
 * @hist_head: history list head
 * @hist_tail: history list tail
 * @hist_start: first history line number
 * @sigint: set when SIGINT was received
 * @interactive: non-zero when standard input is a terminal
 * @waiting: non-zero while waiting for input
 * @prompt_printed: non-zero when the handler already printed a prompt
 */
typedef struct state_s
{
	char **env;
	char *prog;
	char *err_prog;
	int status;
	int line;
	int exit_flag;
	int exit_code;
	alias_t *alias;
	hist_t *hist_head;
	hist_t *hist_tail;
	int hist_start;
	sig_atomic_t sigint;
	int interactive;
	int waiting;
	int prompt_printed;
} state_t;

state_t *state_get(void);

#define g_env (state_get()->env)
#define g_prog (state_get()->prog)
#define g_err_prog (state_get()->err_prog)
#define g_status (state_get()->status)
#define g_line (state_get()->line)
#define g_exit_flag (state_get()->exit_flag)
#define g_exit_code (state_get()->exit_code)
#define g_alias (state_get()->alias)
#define g_hist_head (state_get()->hist_head)
#define g_hist_tail (state_get()->hist_tail)
#define g_hist_start (state_get()->hist_start)
#define g_sigint (state_get()->sigint)
#define g_interactive (state_get()->interactive)
#define g_waiting (state_get()->waiting)
#define g_prompt_printed (state_get()->prompt_printed)

extern char **environ;

size_t _strlen(const char *s);
char *_strdup(const char *s);
int _strcmp(const char *a, const char *b);
char *int_to_str(int n, char *buf);

int env_init(char **envp);
void env_free(void);
char *env_get(const char *name);
char *env_get_n(const char *name, size_t len);
int env_set(const char *name, const char *value);
int env_unset(const char *name);
void env_print(void);
void env_sort_idx(int *idx, size_t count);
char **env_sorted_copy(int *idx, size_t count);

void _write_fd(int fd, const char *s);
void print_error(const char *name, const char *msg);
void print_open_error(const char *prog, const char *file, const char *reason);
void print_bad_number(const char *arg);

char *read_line(int fd);

segment_t *split_segments(const char *line, size_t *count);
void free_segments(segment_t *segs, size_t count);
int execute_line(const char *line);

void scan_emit(scan_t *st);
int scan_append(scan_t *st, const char *s, size_t n);
void scan_expand(scan_t *st, const char *value, int quoted);
void handle_single(scan_t *st, const char *line, size_t *i);
void handle_double(scan_t *st, const char *line, size_t *i);

char *expand_dollar(const char *s, size_t *adv);
void handle_dollar(scan_t *st, const char *line, size_t *i, int quoted);

char **tokenize(const char *line, int *argc, int **quoted);
void free_tokens(char **tokens, int argc, int *quoted);

int seg_is_space(char c);
char *seg_make(const char *line, size_t start, size_t end);
size_t seg_quote_end(const char *line, size_t i, char q);

char *resolve_path(const char *cmd, int *err);

int execute_segment(const char *cmd);
int execute_command(char **argv, int argc);
int exec_external(char **argv);

alias_t *alias_find(const char *name);
int alias_set(const char *name, const char *value);
void alias_free(void);
void print_alias(alias_t *a);
int alias_builtin(int argc, char **argv);
int expand_aliases(char ***argv, int *argc, int **quoted);

int run_builtin(int argc, char **argv);
int builtin_exit(int argc, char **argv);
int builtin_env(int argc, char **argv);
int builtin_setenv(int argc, char **argv);
int builtin_unsetenv(int argc, char **argv);

int builtin_cd(int argc, char **argv);

void history_init(void);
void history_add(const char *line);
int history_builtin(int argc, char **argv);
void history_write(void);
void history_free(void);

int help_builtin(int argc, char **argv);

void sigint_handler(int sig);

#endif
