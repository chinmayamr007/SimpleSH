#include "shell.h"

void sigchld_handler(int sig) {
    (void)sig; 
    // Non-blocking wait to clean up background processes [cite: 1048]
    while (waitpid(-1, NULL, WNOHANG) > 0); 
}

void setup_signals() {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP; // [cite: 1057, 1058]
    sigaction(SIGCHLD, &sa, NULL);           // [cite: 1059]
}
