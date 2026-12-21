# mini-shell

A lightweight Unix-like command-line shell written in C.

---

## How to Build and Run

### Requirements
- A POSIX-compatible environment (Linux, macOS, or WSL on Windows)
- `gcc` and `make`

### Build
```sh
make
```

This compiles the source files into the `mini_shell` binary.

### Run
```sh
./mini_shell
```

To exit the shell, type `exit` or `quit`, or press `Ctrl+D` (EOF).

---

## Features

- **Interactive prompt**: Displays a colored `[mini_shell]$ ` prompt and reads input line by line with `getline()`.
- **Whitespace tokenization & syntax check**: Splits input on spaces, tabs, `\r`, `\n`, and `\a`, growing the token array dynamically in chunks of 64, and reports syntax errors for incomplete or consecutive redirection operators.
- **I/O redirection**: Supports `<` (input), `>` (output overwrite/truncate), and `>>` (output append) for both built-in and external commands.
- **Built-in commands**:
  - `cd [path]` — changes the current working directory (`cd` or `cd ~` goes to `$HOME`; `cd -` switches back to the previous directory).
  - `pwd` — prints the current working directory.
  - `echo [-n] [args...]` — prints arguments separated by spaces; `-n` suppresses the trailing newline, and standalone `$VAR` tokens expand via `env`.
  - `env` — prints all inherited environment variables.
  - `which <cmd...>` — searches `PATH` directories and prints matching command paths.
  - `help` — prints a summary of built-in commands.
  - `exit` / `quit` — exits the shell.
- **External command execution**: Forks a child process (`fork`), applies I/O redirection (`open` + `dup2`), runs direct paths containing `/` (such as `/bin/ls` or `./program`), searches directories in `PATH` with `access(..., X_OK)` and `execve`, falls back to checking the current working directory, and waits (`waitpid`) in the parent while reporting signal terminations (including `SIGSEGV`).

---

## Project File Structure

```text
mini-shell/
├── .gitignore        # Ignore rules for build/editor files
├── Makefile          # Build configuration
├── mini_shell.h      # Constants, structs, and function declarations
├── main.c            # Entry point, shell loop (REPL), and command dispatch
├── input_parser.c    # Input tokenization, redirection parsing, and memory cleanup
├── builtin_cmds.c    # Built-in commands (cd, pwd, echo, env, which, help)
├── helper_func.c     # Helper functions (my_getenv, file_exist, get_path, split_paths)
├── executor.c        # Process creation, I/O redirection (open_io), and execve execution
└── README.md         # Project documentation
```

---

## Future Goals

- Add pipes (`|`) for chaining multiple commands.
- Add quote handling (`'...'`, `"..."`), escaping, and global `$VAR` expansion across all commands.
- Add unspaced redirection parsing (such as `cat<in.txt` or `ls>out.txt`).
- Add custom signal handling (e.g., `Ctrl+C` interrupting child processes without closing the shell).
- Add `export` and `unset` built-ins for modifying environment variables.
