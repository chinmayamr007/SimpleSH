#ifndef SHELL_H
#define SHELL_H

#define _POSIX_C_SOURCE 200809L // Required for sigaction with -std=c99
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_INPUT 1024 // [cite: 106, 795]
#define MAX_ARGS 64    // [cite: 106, 795]

typedef struct Command {
    char *args[MAX_ARGS];
    char *input_file;
    char *output_file;
    int append_mode;
    int background;       // [cite: 230]
    struct Command *next; // For pipelines [cite: 303]
} Command;

void setup_signals(); // [cite: 230, 1053]
#endif
