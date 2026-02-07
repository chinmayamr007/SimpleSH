SimpleSH - A Minimalist POSIX Shell
SimpleSH is a robust, Unix-style shell developed in C99. It serves as a practical implementation of core Operating System concepts, specifically process management, inter-process communication (IPC), and asynchronous signal handling.

## Key Features
Process Management: Implements the Fork-Exec-Wait model to execute external binaries.

Built-in Commands: Includes native support for cd (directory navigation) and exit.

Command Piping: Supports multi-stage pipelines (e.g., ls | grep .c | wc -l) using the pipe() system call.

I/O Redirection: Supports standard output redirection (>), appending (>>), and input redirection (<).

Background Execution: Executes asynchronous tasks with the & operator.

Zombie Prevention: Implements a SIGCHLD handler to reap background processes automatically.

Memory Integrity: 100% leak-free implementation, verified and audited using Valgrind.

## Technical Architecture
SimpleSH is architected into three main components:

The REPL (Read-Eval-Print Loop): Continuously prompts the user, reads input, and parses it into tokens.

The Parser: Converts raw strings into a linked list of Command structures.

The Executor: Manages child processes, file descriptors for redirection, and pipes for communication between processes.

## Getting Started
### Prerequisites
GCC (GNU Compiler Collection)

GNU Make

Linux/Unix Environment

### Build Instructions
To compile the shell using the strict flags defined in the Makefile:

Bash
make
### Running the Shell
Bash
./bin/simplesh
### Running Integration Tests
To verify the 100% success rate across all functional requirements:

Bash
make test
### Memory Audit
To verify memory integrity:

Bash
valgrind --leak-check=full ./bin/simplesh
## Project Structure
src/: Contains main.c (REPL/Logic) and signals.c (Signal handling).

include/: Contains shell.h (Structure definitions).

bin/: Destination for the compiled executable.

run_all_tests.sh: Automated integration test suite.
