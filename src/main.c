#include "shell.h"

// Function to free the linked list of commands to prevent memory leaks [cite: 542, 847]
void free_command_list(Command *head) {
    while (head != NULL) {
        Command *next = head->next;
        free(head);
        head = next;
    }
}

// Function to handle I/O redirection and execute commands [cite: 171, 312]
void execute_command_node(Command *cmd) {
    if (cmd->input_file) {
        int fd = open(cmd->input_file, O_RDONLY);
        if (fd < 0) { perror("open input"); exit(1); }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }
    if (cmd->output_file) {
        int flags = O_WRONLY | O_CREAT | (cmd->append_mode ? O_APPEND : O_TRUNC);
        int fd = open(cmd->output_file, flags, 0644);
        if (fd < 0) { perror("open output"); exit(1); }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    execvp(cmd->args[0], cmd->args);
    perror("execvp");
    exit(1);
}

int main() {
    setup_signals(); // Register SIGCHLD handler for background jobs [cite: 230, 281]
    char input[MAX_INPUT];

    while (1) {
        printf("simplesh> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin)) break; // Handle EOF [cite: 106, 922]
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) continue;

        // Allocate head of the command list [cite: 290, 303]
        Command *head = calloc(1, sizeof(Command));
        Command *current = head;
        int arg_idx = 0;
        char *token = strtok(input, " \t\r\n\a");

        while (token) {
            if (strcmp(token, "|") == 0) { // Command Piping [cite: 186, 318]
                current->next = calloc(1, sizeof(Command));
                current = current->next;
                arg_idx = 0;
            } else if (strcmp(token, "&") == 0) { // Background Job [cite: 230]
                current->background = 1;
            } else if (strcmp(token, ">") == 0) { // Output Redirection [cite: 142]
                current->output_file = strtok(NULL, " \t\r\n\a");
                current->append_mode = 0;
            } else if (strcmp(token, ">>") == 0) { // Append Redirection [cite: 142]
                current->output_file = strtok(NULL, " \t\r\n\a");
                current->append_mode = 1;
            } else if (strcmp(token, "<") == 0) { // Input Redirection [cite: 164]
                current->input_file = strtok(NULL, " \t\r\n\a");
            } else {
                current->args[arg_idx++] = token;
            }
            token = strtok(NULL, " \t\r\n\a");
        }

        if (!head->args[0]) { free_command_list(head); continue; }

        // Built-in Commands [cite: 135, 337]
        if (strcmp(head->args[0], "exit") == 0) { free_command_list(head); break; }
        if (strcmp(head->args[0], "cd") == 0) {
            if (chdir(head->args[1] ? head->args[1] : getenv("HOME")) != 0) perror("cd");
            free_command_list(head);
            continue;
        }

        // Pipeline Logic [cite: 201, 318]
        int num_cmds = 0;
        for (Command *t = head; t; t = t->next) num_cmds++;
        int pipefds[2 * (num_cmds - 1)];
        for (int i = 0; i < num_cmds - 1; i++) pipe(pipefds + i * 2);

        Command *curr_node = head;
        for (int i = 0; i < num_cmds; i++) {
            pid_t pid = fork();
            if (pid == 0) {
                if (i > 0) dup2(pipefds[(i - 1) * 2], STDIN_FILENO);
                if (i < num_cmds - 1) dup2(pipefds[i * 2 + 1], STDOUT_FILENO);
                for (int j = 0; j < 2 * (num_cmds - 1); j++) close(pipefds[j]);
                execute_command_node(curr_node);
            }
            curr_node = curr_node->next;
        }

        for (int i = 0; i < 2 * (num_cmds - 1); i++) close(pipefds[i]);
        if (!head->background) {
            for (int i = 0; i < num_cmds; i++) wait(NULL);
        } else {
            printf("[Background Job Started]\n");
        }

        free_command_list(head); // Clean up memory for this command cycle [cite: 797, 847]
    }
    return 0;
}
