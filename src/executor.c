#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>
#include "parser.h"
#include "jobs.h"

// Handle built-in commands (like cd, pwd, etc.)
int handle_builtin(Command *cmd) {
    if (cmd->arg_count == 0) return 0;

    if (strcmp(cmd->args[0], "cd") == 0) {
        const char *target = (cmd->arg_count > 1) ? cmd->args[1] : getenv("HOME");
        if (chdir(target) != 0) {
            perror("cd");
        }
        return 1;
    }

    // Add more builtins if needed

    return 0;
}

void execute_pipeline(Command *cmd_list, const char *full_cmd) {
    int pipefd[2], in_fd = 0;
    pid_t pid;
    Command *cmd = cmd_list;

    int background = 0;
    // Check if last arg is "&"
    Command *last = cmd_list;
    while (last->next != NULL) last = last->next;
    int argc = 0;
    while (last->args[argc] != NULL) argc++;
    if (argc > 0 && strcmp(last->args[argc-1], "&") == 0) {
        background = 1;
        free(last->args[argc-1]);
        last->args[argc-1] = NULL;
    }

    while (cmd != NULL) {
        if (cmd->next != NULL) {
            if (pipe(pipefd) < 0) {
                perror("pipe");
                exit(1);
            }
        }

        pid = fork();
        if (pid == 0) {
            // --- Child process ---
            signal(SIGINT, SIG_DFL);
            signal(SIGTSTP, SIG_DFL);

            if (in_fd != 0) {
                dup2(in_fd, STDIN_FILENO);
                close(in_fd);
            }
            if (cmd->input_file) {
                int fd_in = open(cmd->input_file, O_RDONLY);
                if (fd_in < 0) { perror("open input"); exit(1); }
                dup2(fd_in, STDIN_FILENO);
                close(fd_in);
            }

            if (cmd->next != NULL) {
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[0]);
                close(pipefd[1]);
            }
            if (cmd->output_file) {
                int fd_out;
                if (cmd->append)
                    fd_out = open(cmd->output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
                else
                    fd_out = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd_out < 0) { perror("open output"); exit(1); }
                dup2(fd_out, STDOUT_FILENO);
                close(fd_out);
            }

            execvp(cmd->args[0], cmd->args);
            perror("execvp");
            exit(1);

        } else if (pid > 0) {
            // --- Parent (shell) ---
            signal(SIGINT, SIG_IGN);
            signal(SIGTSTP, SIG_IGN);
	    
	    add_job(pid, full_cmd, RUNNING);

            // Add foreground jobs to the job list
            if (!background) {
                 int status;
            	 waitpid(pid, &status, WUNTRACED);
            	 if (WIFSTOPPED(status)) {
        		update_job_status(pid, STOPPED);
    		 }
	    }

            if (cmd->next != NULL) {
                close(pipefd[1]);
                in_fd = pipefd[0];
            }

            cmd = cmd->next;
        } else {
            perror("fork");
            exit(1);
        }
    }
}

