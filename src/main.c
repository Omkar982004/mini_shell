#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "parser.h"
#include "executor.h"
#include "jobs.h"
#include <sys/wait.h>   // for waitpid, WNOHANG, WUNTRACED, WCONTINUED


void sigchld_handler(int sig) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED)) > 0) {
        if (WIFEXITED(status) || WIFSIGNALED(status)) {
            update_job_status(pid, DONE);
        } else if (WIFSTOPPED(status)) {
            update_job_status(pid, STOPPED);  // ← mark stopped jobs
        } else if (WIFCONTINUED(status)) {
            update_job_status(pid, RUNNING);
        }
    }
}


int main() {
    char input[1024];
    Command *cmd_list;

    // Use sigaction for reliable SIGCHLD handling
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;  // restart interrupted syscalls
    sigaction(SIGCHLD, &sa, NULL);

    // Ignore SIGTSTP and SIGINT in the shell
    signal(SIGTSTP, SIG_IGN);
    signal(SIGINT, SIG_IGN);

    while (1) {
        // Print prompt
        printf("mini-shell> ");
        fflush(stdout);

        // Read input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break; // exit on Ctrl+D
        }
        input[strcspn(input, "\n")] = 0; // remove newline

        // Exit command
        if (strcmp(input, "exit") == 0)
            break;

        // Built-in job control commands
        if (strncmp(input, "jobs", 4) == 0) {
            print_jobs();
            remove_done_jobs();
            continue;
        } else if (strncmp(input, "fg", 2) == 0) {
            int job_id = atoi(input + 3);
            bring_job_foreground(job_id);
            continue;
        } else if (strncmp(input, "bg", 2) == 0) {
            int job_id = atoi(input + 3);
            continue_job_background(job_id);
            continue;
        }

        // Parse input into linked list of Command structs
        cmd_list = parse_input(input);

        if (cmd_list != NULL) {
            // Execute commands (built-in, external, pipelines, redirection)
            execute_pipeline(cmd_list, input);

            // Free dynamically allocated memory after execution
            free_command_list(cmd_list);
        }
    }

    printf("Bye!\n");
    return 0;
}

