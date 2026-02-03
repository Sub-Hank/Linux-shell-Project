/*-------OS Homework ------------*/
/*-------Subhankar Baidya -----*/
/*------- Building linux shell -------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>

#define MAX_ARGS 256
#define MAX_SUBCOMMANDS 10

// Struct to hold parsed command information
typedef struct {
    char *args[MAX_ARGS];  // Command arguments
    char *inFile;          // Input redirection file (if any)
    char *outFile;         // Output redirection file (if any)
} Command;

/**
 * Trims leading and trailing whitespace from a given string.
 */
void trim_whitespace(char *str) {
    int len = strlen(str);

    // Trim trailing spaces
    while (len > 0 && isspace(str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }

    // Trim leading spaces
    char *start = str;
    while (isspace(*start)) {
        start++;
    }

    if (start != str) {
        memmove(str, start, len - (start - str) + 1);
    }
}

/**
 * Parses an individual command segment, handling arguments and redirections.
 */
void parse_subcommand(char *cmd_segment, Command *cmd) {
    char *tokens[MAX_ARGS];
    int token_count = 0;
    char *saveptr;

    // Initialize struct fields
    cmd->inFile = NULL;
    cmd->outFile = NULL;
    for (int i = 0; i < MAX_ARGS; i++) {
        cmd->args[i] = NULL;
    }

    // Tokenize command by spaces/tabs
    char *token = strtok_r(cmd_segment, " \t", &saveptr);
    while (token != NULL && token_count < MAX_ARGS - 1) {
        tokens[token_count++] = token;
        token = strtok_r(NULL, " \t", &saveptr);
    }
    tokens[token_count] = NULL;

    // Process tokens and handle I/O redirection
    int arg_index = 0;
    for (int i = 0; i < token_count; i++) {
        if (strcmp(tokens[i], "<") == 0) {
            if (i + 1 >= token_count) {
                fprintf(stderr, "Error: Missing input file after '<'\n");
                exit(EXIT_FAILURE);
            }
            cmd->inFile = tokens[++i];  // Store input file
        } else if (strcmp(tokens[i], ">") == 0) {
            if (i + 1 >= token_count) {
                fprintf(stderr, "Error: Missing output file after '>'\n");
                exit(EXIT_FAILURE);
            }
            cmd->outFile = tokens[++i];  // Store output file
        } else {
            cmd->args[arg_index++] = tokens[i];  // Store command argument
        }
    }
    cmd->args[arg_index] = NULL;  // Null-terminate the argument list
}

int main() {
    char input_buffer[1024];  // Buffer to store user input

    while (1) {
        printf("myshell> ");
        fflush(stdout);

        // Read input from user
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) {
            printf("\n");
            break;  // Exit on EOF (Ctrl+D)
        }

        // Remove newline character
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        if (strcmp(input_buffer, "exit") == 0) {
            break;  // Exit the shell
        }

        // Split the command into separate segments using '|'
        char *cmd_segments[MAX_SUBCOMMANDS];
        int num_commands = 0;
        char *saveptr;

        char *token = strtok_r(input_buffer, "|", &saveptr);
        while (token != NULL && num_commands < MAX_SUBCOMMANDS) {
            cmd_segments[num_commands++] = token;
            token = strtok_r(NULL, "|", &saveptr);
        }

        if (num_commands == 0) {
            continue;  // No valid command entered
        }

        // Trim whitespace and parse each subcommand
        Command parsed_commands[MAX_SUBCOMMANDS];
        for (int i = 0; i < num_commands; i++) {
            trim_whitespace(cmd_segments[i]);
            parse_subcommand(cmd_segments[i], &parsed_commands[i]);
        }

        // Create pipes for inter-process communication
        int num_pipes = num_commands - 1;
        int pipe_fds[MAX_SUBCOMMANDS - 1][2];

        for (int i = 0; i < num_pipes; i++) {
            if (pipe(pipe_fds[i]) == -1) {
                perror("pipe");
                exit(EXIT_FAILURE);
            }
        }

        // Fork child processes for each command
        pid_t pids[MAX_SUBCOMMANDS];

        for (int i = 0; i < num_commands; i++) {
            pids[i] = fork();

            if (pids[i] == -1) {
                perror("fork");
                exit(EXIT_FAILURE);
            } else if (pids[i] == 0) {  // Child process

                // Handle input redirection
                if (parsed_commands[i].inFile != NULL) {
                    int in_fd = open(parsed_commands[i].inFile, O_RDONLY);
                    if (in_fd < 0) {
                        perror("open input file");
                        exit(EXIT_FAILURE);
                    }
                    dup2(in_fd, STDIN_FILENO);
                    close(in_fd);
                } else if (i > 0) {  
                    // Read from previous pipe
                    dup2(pipe_fds[i - 1][0], STDIN_FILENO);
                }

                // Handle output redirection
                if (parsed_commands[i].outFile != NULL) {
                    int out_fd = open(parsed_commands[i].outFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (out_fd < 0) {
                        perror("open output file");
                        exit(EXIT_FAILURE);
                    }
                    dup2(out_fd, STDOUT_FILENO);
                    close(out_fd);
                } else if (i < num_commands - 1) {
                    // Write to next pipe
                    dup2(pipe_fds[i][1], STDOUT_FILENO);
                }

                // Close all pipe file descriptors in the child
                for (int j = 0; j < num_pipes; j++) {
                    close(pipe_fds[j][0]);
                    close(pipe_fds[j][1]);
                }

                // Execute command
                execvp(parsed_commands[i].args[0], parsed_commands[i].args);
                perror("execvp");
                exit(EXIT_FAILURE);
            }
        }

        // Parent process: close all pipe ends
        for (int i = 0; i < num_pipes; i++) {
            close(pipe_fds[i][0]);
            close(pipe_fds[i][1]);
        }

        // Wait for all child processes to finish
        for (int i = 0; i < num_commands; i++) {
            int status;
            waitpid(pids[i], &status, 0);
        }
    }

    return 0;
}

