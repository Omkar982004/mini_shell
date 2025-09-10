#ifndef EXECUTOR_H
#define EXECUTOR_H

typedef struct Command {
    char **args;          // Argument array
    int arg_count;        // Number of arguments
    char *input_file;     // For '<' redirection
    char *output_file;    // For '>' or '>>' redirection
    int append;           // 1 if '>>', 0 if '>'
    struct Command *next; // Next command in pipeline
} Command;

// Execute a pipeline of commands

void execute_pipeline(Command *cmd_list, const char *cmdline);

#endif

