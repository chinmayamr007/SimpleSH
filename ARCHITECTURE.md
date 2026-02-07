# SimpleSH Architecture

## Process Flow
The shell operates on a **Read-Eval-Print Loop (REPL)**. 
1. **Parser**: Tokenizes input using `strtok` into a linked list of `Command` nodes.
2. **Executor**: 
   - Uses `pipe()` to create communication channels between commands.
   - Uses `fork()` to spawn child processes.
   - Uses `dup2()` to map file descriptors for redirection and piping.
   - Uses `execvp()` to load programs from the system PATH.



## Signal Handling
To comply with **FR-7.5**, a `SIGCHLD` handler is implemented in `signals.c`. This ensures that whenever a background process finishes, the parent "reaps" the exit status using `waitpid` with the `WNOHANG` flag, preventing memory-wasting zombie processes.
