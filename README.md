# Simple Shell

`hsh` is a simple UNIX command line interpreter written in C for the
Holberton School "C - Simple Shell" project. It reads commands from
standard input, executes them with `fork` and `execve`, and supports a
set of shell built-ins, operators, variable expansion, aliases and
history.

## Compilation

The shell is compiled on Ubuntu 20.04 LTS with:

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```sh
$ ./hsh
$ /bin/ls
AUTHORS  README.md  ...
$ exit
$
```

Non-interactive mode:

```sh
$ echo "/bin/ls" | ./hsh
AUTHORS  README.md  ...
$
```

File mode:

```sh
$ cat commands
/bin/ls
/bin/pwd
$ ./hsh commands
```

In file mode no prompt is printed and standard input is not read.

## Built-ins

| Command | Description |
| --- | --- |
| `exit [STATUS]` | Exit the shell, optionally with the given status. |
| `env` | Print the current environment. |
| `setenv VARIABLE VALUE` | Create or update an environment variable. |
| `unsetenv VARIABLE` | Remove an environment variable. |
| `cd [DIRECTORY]` | Change the current directory. Updates `PWD` and `OLDPWD`. |
| `alias [NAME[='VALUE'] ...]` | Define or display aliases. |
| `help [BUILTIN]` | Display help for the shell built-ins. |
| `history` | Display the command history with line numbers. |

`cd -` changes to `OLDPWD` and prints the new directory. `cd` without an
argument uses `HOME`.

## Operators

Commands can be separated with `;` and combined with the logical
operators `&&` and `||`.

```sh
$ echo hello ; echo world
hello
world
$ /bin/ls /var && echo ok
backups  cache  ...
ok
```

## Variables and comments

The shell expands `$VARIABLE`, `$?` (last exit status) and `$$` (shell
process ID). A word starting with `#` starts a comment.

```sh
$ echo $HOME
/home/user
$ echo $$ # this is a comment
12345
```

## Files

| File | Description |
| --- | --- |
| `shell.h` | Header with prototypes and shared structures. |
| `main.c` | Entry point and input handling. |
| `readline.c` | Custom line reader using `read`. |
| `parser.c`, `scan.c`, `expand.c`, `tokenizer.c` | Parsing, quoting and expansion. |
| `execute.c`, `path.c` | Command execution and `PATH` resolution. |
| `builtins.c`, `cd.c`, `alias.c`, `alias_expand.c` | Built-ins and aliases. |
| `history.c`, `history_io.c` | History management. |
| `env.c`, `env_update.c`, `env_print.c` | Environment management. |
| `help.c`, `errors.c`, `strings.c`, `signals.c`, `globals.c` | Helpers. |

## Authors

See the `AUTHORS` file.
