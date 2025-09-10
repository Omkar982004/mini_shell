# MiniShell

MiniShell is a simple Unix-like command-line shell implemented in C. It supports pipelines, I/O redirection, background jobs, job control, and some basic built-in commands.

---

## Features

- Execute external commands with arguments (e.g., `ls -l`).
- Support for **pipelines** (e.g., `ls -l | grep .c`).
- Input and output redirection:
  - Input: `cat < file.txt`
  - Output: `echo hello > out.txt` or `echo hello >> out.txt`
- Background execution using `&` (e.g., `sleep 10 &`).
- Basic **job control**:
  - List jobs: `jobs`
  - Bring job to foreground: `fg <job_id>`
  - Continue job in background: `bg <job_id>`
- Handles signals (`Ctrl+C` to interrupt, `Ctrl+Z` to suspend jobs).
- **Built-in commands**:
  - `cd [directory]` – change current directory (defaults to home if no directory specified)
  - `exit` – exit the shell

---

## Installation:

1. Clone the repository:

```bash
git clone https://github.com/Omkar982004/mini_shell.git
cd mini_shell
make
./bin/mini_shell

```
---

## Usage:

```bash
mini-shell> ls -l
mini-shell> cat < file.txt
mini-shell> echo "Hello World" > out.txt
mini-shell> sleep 10 &
mini-shell> jobs
mini-shell> fg 1
mini-shell> bg 1
mini-shell> cd /path/to/directory
mini-shell> exit
```
---
## Project Structure :

```bash
MiniShell/
├── include/          # Header files
│   ├── parser.h
│   ├── executor.h
│   └── jobs.h
├── src/              # Source files
│   ├── main.c
│   ├── parser.c
│   ├── executor.c
│   └── jobs.c
├── bin/              # Compiled executable (after make)
├── Makefile
└── README.md
```
