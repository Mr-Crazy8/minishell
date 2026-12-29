# minishell

A small bash, written in C by two people at 1337, the 42 school in Morocco.

<picture><source media="(prefers-color-scheme: dark)" srcset="assets/pipe-dark.svg"><img src="assets/pipe-light.svg" width="100%" alt="cat << END | tr a-z A-Z. The words go from cat through the pipe to tr, and come out in capitals."></picture>

You type a line. The shell cuts it into pieces, starts one process for each command, and joins them with pipes.

## Run it

You need `make`, a C compiler and the `readline` library.

```sh
git clone https://github.com/Mr-Crazy8/minishell.git
cd minishell
make
./minishell
```

## A real session

```console
minishell $> export SCHOOL=1337
minishell $> echo "hello from $SCHOOL"
hello from 1337
minishell $> echo '$SCHOOL stays text'
$SCHOOL stays text
minishell $> ls nowhere
ls: cannot access 'nowhere': No such file or directory
minishell $> echo $?
2
minishell $> cat << END | tr a-z A-Z
> it can read a heredoc
> END
IT CAN READ A HEREDOC
minishell $> echo |
minishell:  syntax error near unexpected token `|'
```

## What it can do

- **Commands:** runs any program it finds in `PATH`, and joins them with `|`
- **Redirections:** `<`, `>`, `>>` and heredocs with `<<`
- **Variables:** `$NAME` and `$?`, with single and double quotes
- **Built in:** `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`

It does not have `&&`, `||`, `;` or `*`.

## How a line is handled

1. **Lexer:** cuts the line into tokens
2. **Syntax check:** stops on mistakes such as a pipe with nothing after it
3. **Parser:** turns the tokens into a list of commands with their arguments and redirections
4. **Expansion:** replaces the variables and removes the quotes
5. **Execution:** opens the files, creates the pipes and starts the processes

## Who did what

- [Anas El Mendili](https://github.com/Mr-Crazy8): lexer, parser, variable expansion, heredocs, `cd` and `echo`
- [ayoakouh](https://github.com/ayoakouh): syntax check, most of the execution, pipes, redirections and the other built-in commands
