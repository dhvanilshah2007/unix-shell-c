# mini-shell

A lightweight Unix-like command-line shell written in C.

---

## How to Build and Run

### Requirements
- A POSIX-compatible environment (Linux, macOS, or WSL on Windows)
- `gcc` (with C23 support for `true`, or GCC 15+ / `-std=gnu23`) and `make`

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

- **Interactive prompt**: Displays `[mini_shell]> ` and reads input line by line with `getline()`.
- **Whitespace tokenization**: Splits input on spaces, tabs, `\r`, `\n`, and `\a`, growing the token array dynamically in chunks of 64.
- **Built-in commands**:
  - `cd [path]` — changes the current working directory (`cd` or `cd ~` goes to `$HOME`; `cd -` switches back to the previous directory).
  - `pwd` — prints the current working directory.
  - `echo [-n] [args...]` — prints arguments separated by spaces; `-n` suppresses the trailing newline, and standalone `$VAR` tokens expand via `env`.
  - `env` — prints all inherited environment variables.
  - `which <cmd...>` — searches `PATH` directories and prints matching command paths.
  - `help` — prints a summary of built-in commands.
  - `exit` / `quit` — exits the shell.
- **External command execution**: Forks a child process (`fork`), runs direct paths containing `/` (such as `/bin/ls` or `./program`), searches directories in `PATH` with `access(..., X_OK)` and `execve`, falls back to checking the current working directory, and waits (`waitpid`) in the parent while reporting signal terminations (including `SIGSEGV`).

---

## Project File Structure

```text
mini-shell/
├── .gitignore        # Ignore rules for build/editor files
├── Makefile          # Build configuration
├── mini_shell.h      # Constants, macros, and function declarations
├── main.c            # Entry point, shell loop (REPL), and command dispatch
├── input_parser.c    # Input tokenization and argument memory cleanup
├── builtin_cmds.c    # Built-in commands (cd, pwd, echo, env, which, help)
├── helper_func.c     # Helper functions (my_getenv, file_exist)
├── executor.c        # Process creation, PATH lookup, and execve execution
└── README.md         # Project documentation
```

---

## Future Improvements

- Add quote handling (`'...'`, `"..."`), escaping, and global `$VAR` expansion across all commands.
- Add pipes (`|`), I/O redirection (`<`, `>`, `>>`), and custom signal handling.
- Add `export` and `unset` built-ins for modifying environment variables.
