#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// Helper: duplicate string safely
char* strdup_safe(const char *s) {
    char *dup = malloc(strlen(s) + 1);
    if (!dup) {
        perror("malloc");
        exit(1);
    }
    strcpy(dup, s);
    return dup;
}

// Parse input into linked list of Command structs
Command* parse_input(const char *input) {
    char *line = strdup_safe(input);  // copy input
    char *token;
    Command *head = NULL, *prev = NULL;

    token = strtok(line, "|");  // split by pipe
    while (token != NULL) {
        Command *cmd = malloc(sizeof(Command));
        if (!cmd) {
            perror("malloc");
            exit(1);
        }
        cmd->args = malloc(sizeof(char*) * 100); // max 100 args
        cmd->arg_count = 0;
        cmd->input_file = NULL;
        cmd->output_file = NULL;
        cmd->append = 0;
        cmd->next = NULL;

        char *subtoken = strtok(token, " "); // split by space
        while (subtoken != NULL) {
            if (strcmp(subtoken, "<") == 0) {
                subtoken = strtok(NULL, " ");
                if (subtoken) cmd->input_file = strdup_safe(subtoken);
            } else if (strcmp(subtoken, ">") == 0) {
                subtoken = strtok(NULL, " ");
                if (subtoken) {
                    cmd->output_file = strdup_safe(subtoken);
                    cmd->append = 0;
                }
            } else if (strcmp(subtoken, ">>") == 0) {
                subtoken = strtok(NULL, " ");
                if (subtoken) {
                    cmd->output_file = strdup_safe(subtoken);
                    cmd->append = 1;
                }
            } else {
                cmd->args[cmd->arg_count++] = strdup_safe(subtoken);
            }
            subtoken = strtok(NULL, " ");
        }
        cmd->args[cmd->arg_count] = NULL;

        if (prev == NULL)
            head = cmd;
        else
            prev->next = cmd;

        prev = cmd;
        token = strtok(NULL, "|");
    }

    free(line);
    return head;
}

// Free memory allocated for Command linked list
void free_command_list(Command *head) {
    Command *current = head;
    while (current != NULL) {
        Command *next = current->next;
        for (int i = 0; i < current->arg_count; i++)
            free(current->args[i]);
        free(current->args);
        if (current->input_file) free(current->input_file);
        if (current->output_file) free(current->output_file);
        free(current);
        current = next;
    }
}

