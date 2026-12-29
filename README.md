# unix-shell-c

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

## Features and Quirks

### Features
- **Interactive prompt**: Displays a colored `[mini_shell]$ ` prompt and reads input line by line with `getline()`.
- **Tokenization & syntax checking**: Splits input on whitespace (` `, `\t`, `\r`, `\n`, `\a`) and operators (`|`, `&`, `<`, `>`, `>>`)—including unspaced forms like `cat<in.txt`, `ls|wc`, or `sleep 5&`—growing command and argument arrays dynamically and reporting syntax errors for incomplete or misplaced operators.
- **Pipelines (`|`)**: Chains multiple commands concurrently using rolling pipes, supporting both built-in and external commands in pipeline stages.
- **I/O redirection**: Supports `<` (input), `>` (output overwrite/truncate), and `>>` (output append) for built-in commands, external commands, redirection-only lines, and individual pipeline stages.
- **Background execution (`&`)**: Runs external commands, built-ins, and entire pipelines in the background without blocking the prompt, isolates them in their own process group (`setpgid`) with `/dev/null` `stdin` when unredirected, and reaps finished jobs (`waitpid` with `WNOHANG`) before each prompt while printing `[id] pid` and `[id]+ Done` notices.
- **Signal handling**: Catches `SIGINT` (`Ctrl+C`) to interrupt foreground commands or refresh the prompt without closing the shell, ignores `SIGQUIT` (`Ctrl+\`) and `SIGTSTP` (`Ctrl+Z`) in the parent shell, and restores default signal dispositions (`SIG_DFL`) for child processes.
- **Built-in commands**:
  - `cd [path]` — changes the current working directory (`cd` or `cd ~` goes to `$HOME`; `cd -` switches back to the previous directory).
  - `pwd` — prints the current working directory.
  - `echo [-n] [args...]` — prints arguments separated by spaces; `-n` suppresses the trailing newline, and standalone `$VAR` tokens expand via `env`.
  - `env` — prints all inherited environment variables.
  - `which <cmd...>` — searches `PATH` directories and prints matching executable paths.
  - `help` — prints a summary of built-in commands.
  - `exit` / `quit` — exits the shell.
- **External command execution**: Forks child processes (`fork`), applies I/O redirection (`open` + `dup2`), runs direct paths containing `/` (such as `/bin/ls` or `./program`), searches directories in `PATH` with `access(..., X_OK)` and `execve`, falls back to checking the current working directory, and waits (`waitpid`) in the parent while reporting signal terminations (including `SIGSEGV`).

### Quirks
- **No quoting or escaping**: Quotes (`'...'`, `"..."`) and backslashes (`\`) are treated as literal characters, so arguments containing spaces or literal `|`, `<`, `>`, or `&` cannot be escaped.
- **Limited `$VAR` expansion**: Environment variable expansion only works in `echo` and only when an entire token begins with `$` (for example, `echo $HOME` expands, while `echo $HOME/bin` or `ls $HOME` does not).
- **Multiple redirections keep only the last file**: For commands like `ls > a.txt > b.txt`, only the final target per stream (`b.txt`) is opened; earlier files (`a.txt`) are not created or truncated.
- **`which` prints all `PATH` matches**: `which` prints every matching executable across all `PATH` directories instead of stopping at the first match, and does not report built-in commands.
- **Limited `cd` tilde & path size**: `cd ~` only expands standalone `~` (not `~/subdir`), and the previous-directory buffer (`initial_dir`) has a fixed `MAX_PATH` (`1024`-byte) capacity.
- **Empty/unset `PATH` skips `cwd` fallback**: If `PATH` is unset or empty (`""`), external command lookup returns early without falling back to the current working directory.
- **Background job limits & prompt-time reaping**: Up to `MAX_JOBS` (`64`) concurrent background jobs are tracked; completion messages (`[id]+ Done`) appear before the next prompt rather than asynchronously while idle, and job-control built-ins (`jobs`, `fg`, `bg`) are not present.
- **Read-only environment**: `export` and `unset` are not implemented, so the shell uses the inherited `env` as-is.
- **POSIX-only**: Depends on POSIX system calls (`fork`, `execve`, `pipe`, `dup2`, `sigaction`, `setpgid`, `getline`), requiring Linux, macOS, or WSL on Windows.

---

## Project File Structure

```text
unix-shell-c/
├── .gitignore        # Ignore rules for build/editor files
├── LICENSE           # Project license
├── Makefile          # Build configuration
├── mini_shell.h      # Constants, structs, and function declarations
├── main.c            # Entry point, shell loop (REPL), and command dispatch
├── input_parser.c    # Tokenization, pipeline/redirection/background parsing, cleanup
├── builtin_cmds.c    # Built-in commands (cd, pwd, echo, env, which, help)
├── helper_func.c     # Helper functions (my_getenv, file_exist, get_path, split_paths, is_builtin_cmd)
├── executor.c        # Single-command execution, I/O redirection (open_io), and execve
├── pipelines.c       # Multi-command pipeline execution and pipe descriptor wiring
├── bg_jobs.c         # Background job table registration and non-blocking reaping
├── signals.c         # Shell signal setup and child signal reset
└── README.md         # Project documentation
```

---

## Future Improvements

- Add quote handling (`'...'`, `"..."`), escaping, and global `$VAR` expansion across all commands.
- Add job control built-ins (`jobs`, `fg`, `bg`) and stopped-job (`SIGTSTP`) support.
- Add `export` and `unset` built-ins for modifying environment variables.
- Add command history and tab completion.
