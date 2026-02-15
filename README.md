# Simple Unix Shell (C Implementation)

A lightweight, functional Unix shell built from scratch in C. This project explores the fundamentals of system calls, process management, and the lifecycle of a command execution within a POSIX-compliant environment.

## Overview
The goal of this project is to demystify how a shell works by implementing a "Read-Evaluate-Print Loop" (REPL). It currently handles command parsing and process execution by interfacing directly with the Linux kernel via system calls like `fork()`, `exec()`, and `wait()`.

## Current Features (Completed)

### 1. Command Parsing & Tokenization
* **Buffer Management:** Uses `fgets` to read user input with strict boundary checks to prevent buffer overflows.
* **String Tokenization:** Dynamically parses raw input into an array of pointers (`char *args[]`), ensuring the array is `NULL` terminated for compatibility with `execvp`.
* **Sanitization:** Automatically strips trailing newlines and carriage returns for clean execution.

### 2. Process Lifecycle Management
* **Process Forking:** Utilizes `fork()` to create a child process for command execution while maintaining the shell's parent process.
* **Execution:** Leverages the `exec` family of functions to replace the child process image with the requested system command (e.g., `ls`, `pwd`, `clear`).
* **Synchronization:** Implements `wait()` to ensure the parent shell remains responsive and only prompts for new input after the child process has terminated.
* **Built-in Exit:** Includes a hardcoded `exit` command to handle graceful termination of the shell session.

## Roadmap & Upcoming Features

### Phase 3: Environment & Signals (In Progress)
- [ ] **Native `cd` Implementation:** Moving beyond `execvp` to handle directory changes using the `chdir()` system call.
- [ ] **Signal Handling:** Implementing signal masks to ensure `Ctrl+C` (SIGINT) only terminates child processes, not the shell itself.

### Phase 4: Advanced I/O & IPC
- [ ] **I/O Redirection:** Using `dup2()` to redirect standard input/output to files (e.g., `command > file`).
- [ ] **Piping:** Implementing Inter-Process Communication (IPC) via `pipe()` to chain commands together.
- [ ] **Background Execution:** Adding support for the `&` operator to run asynchronous tasks.

## How to Run
1. Clone the repository.
2. Compile the source:
   ```bash
   gcc -o myshell unixshell.c