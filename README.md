*This project has been created as part of the 42 curriculum by dohyeki2.*

## Description
Minishell is a project to create a simple, interactive shell program.
The goal of this project is to recreate a basic Bash-like environment in order to understand process creation, synchronization, parsing, and file descriptor management.

### Core Features:
* **Prompt & History**: Displays a prompt and maintains a working command history using the `readline` library.
* **Execution**: Searches and launches executables based on the `PATH` variable or via relative/absolute paths.
* **Built-in Commands**:
  * `echo` with the `-n` option.
  * `cd` with relative or absolute paths.
  * `pwd`, `export`, `unset`, `env`, and `exit` with Bash-like behaviors within the project scope.
* **Parsing & Quotes**: Handles token parsing, single quotes (`'`), and double quotes (`"`) with Bash-like expansion rules.
* **Redirections**: Supports input (`<`), output (`>`), append output (`>>`), and here-document (`<<`).
* **Pipes (`|`)**: Connects the output of one command to the input of the next in a pipeline.
* **Environment Variables**: Expands environment variables (e.g., `$VAR`) and the exit status of the last executed command (`$?`).
* **Signal Handling**: Implements Bash-like behavior for `ctrl-C`, `ctrl-D`, and `ctrl-\`.

### Tech Stack
* C language (following 42 Norm)
* Shell parsing and file descriptor management
* Process management (`fork`, `execve`, `pipe`, `dup2`)
* Signal handling (`signal`)
* `readline` library and `valgrind`

## Instructions

### Prerequisites
* GCC compiler
* `readline` library
```bash
sudo apt install -y build-essential libreadline-dev
```

### Compilation
The project includes a `Makefile` that compiles the source code. It supports the following targets: `all`, `clean`, `fclean`, and `re`.
To compile the project, simply run:
```bash
make
```

## Execution
After successful compilation, start the shell by running:
```bash
./minishell
```
You will then be able to execute commands, test built-ins, redirections, pipes, and environment variable expansion in the minishell prompt.

## Resources
* **Bash Reference Manual**: Main reference used to understand and replicate standard shell behaviors.
* **man pages**: `readline(3)`, `fork(2)`, `execve(2)`, `pipe(2)`, `dup2(2)`, `signal(2)`.

* **AI Usage**: AI was utilized to gain a deeper understanding of the detailed mechanics of Bash and shells. It was not involved in the overall project design or the core parsing logic. Instead, it served strictly as a supplementary tool to help identify the root causes of unexpected errors and to obtain advice on debugging directions.