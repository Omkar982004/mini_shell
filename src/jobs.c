#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "jobs.h"

static Job *job_list = NULL;
static int next_job_id = 1;

void add_job(pid_t pid, const char *cmd, JobStatus status) {
    Job *job = malloc(sizeof(Job));
    job->job_id = next_job_id++;
    job->pid = pid;
    strncpy(job->command, cmd, sizeof(job->command)-1);
    job->status = status;
    job->next = job_list;
    job_list = job;
}

void update_job_status(pid_t pid, JobStatus status) {
    for (Job *j = job_list; j != NULL; j = j->next) {
        if (j->pid == pid) {
            j->status = status;
            break;
        }
    }
}

void remove_done_jobs() {
    Job **indirect = &job_list;
    while (*indirect) {
        if ((*indirect)->status == DONE) {
            Job *tmp = *indirect;
            *indirect = tmp->next;
            free(tmp);
        } else {
            indirect = &(*indirect)->next;
        }
    }
}

void print_jobs() {
    for (Job *j = job_list; j != NULL; j = j->next) {
        const char *status_str = (j->status == RUNNING) ? "Running" :
                                 (j->status == STOPPED) ? "Stopped" : "Done";
        printf("[%d] %d %s %s\n", j->job_id, j->pid, status_str, j->command);
    }
}

Job *find_job_by_id(int job_id) {
    for (Job *j = job_list; j != NULL; j = j->next) {
        if (j->job_id == job_id)
            return j;
    }
    return NULL;
}

void bring_job_foreground(int job_id) {
    Job *j = find_job_by_id(job_id);
    if (j == NULL) {
        printf("fg: no such job\n");
        return;
    }
    kill(j->pid, SIGCONT);
    waitpid(j->pid, NULL, 0);
    j->status = DONE;
}

void continue_job_background(int job_id) {
    Job *j = find_job_by_id(job_id);
    if (j == NULL) {
        printf("bg: no such job\n");
        return;
    }
    kill(j->pid, SIGCONT);
    j->status = RUNNING;
}

