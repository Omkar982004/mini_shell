#ifndef JOBS_H
#define JOBS_H

typedef enum { RUNNING, STOPPED, DONE } JobStatus;

typedef struct Job {
    int job_id;
    pid_t pid;
    char command[256];
    JobStatus status;
    struct Job *next;
} Job;

void add_job(pid_t pid, const char *cmd, JobStatus status);
void update_job_status(pid_t pid, JobStatus status);
void remove_done_jobs();
void print_jobs();
Job *find_job_by_id(int job_id);
void bring_job_foreground(int job_id);
void continue_job_background(int job_id);

#endif

