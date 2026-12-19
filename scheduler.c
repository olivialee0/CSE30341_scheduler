/* scheduler.c: PQSH Scheduler */

#include "pqsh/utils.h"
#include "pqsh/scheduler.h"
#include "pqsh/timestamp.h"

#include <errno.h>
#include <sys/wait.h>

/* Global Variables */

Scheduler PQSHScheduler = {
    .policy = FIFO_POLICY,
    .cores = 1,
    .timeout = 250000,
    .event = EVENT_INPUT,
};

/* Functions */

/**
 * Add new command to waiting queue.
 * @param   s       Pointer to Scheduler structure.
 * @param   command Command string for new Process.
 **/
void scheduler_add(Scheduler *s, const char *command)
{
    /* TODO: Implement */
    fprintf(stdout, "Added process \"%s\" to waiting queue.\n", command);
    Process *p = process_create(command);
    p->arrival_time = timestamp();
    queue_push(&s->waiting, p); // push new process to the tail of the waiting queue
}

/**
 * Display status of queues in Scheduler.
 * @param   s       Pointer to Scheduler structure.
 * @param   queue   Bitmask specifying which queues to display.
 **/
void scheduler_status(Scheduler *s, int queue)
{
    printf("Running = %4lu, Waiting = %4lu, Finished = %4lu, Turnaround = %05.2lf, Response = %05.2lf\n\n", s->running.size, s->waiting.size, s->finished.size, s->total_turnaround_time / s->finished.size, s->total_response_time / s->finished.size);
    /* TODO: Complete implementation. */
    if ((queue == 0 || queue == RUNNING) && s->running.head != NULL)
    {
        printf("Running queue: \n");
        queue_dump(&s->running, stdout);
    }
    if ((queue == 0 || queue == WAITING) && s->waiting.head != NULL)
    {
        printf("Waiting queue: \n");
        queue_dump(&s->waiting, stdout);
    }
    if ((queue == 0 || queue == FINISHED) && s->finished.head != NULL)
    {
        printf("Finished queue: \n");
        queue_dump(&s->finished, stdout);
    }
}

/**
 * Schedule next process using appropriate policy.
 * @param   s       Pointer to Scheduler structure.
 **/
void scheduler_next(Scheduler *s)
{
    /* TODO: Dispatch to appropriate scheduler function. */
    if (s->policy == FIFO_POLICY)
    {
        scheduler_fifo(s);
    }
    else if (s->policy == RDRN_POLICY)
    {
        scheduler_rdrn(s);
    }
}

/**
 * Wait for any children and remove from queues and update metrics.
 * @param   s       Pointer to Scheduler structure.
 **/
void scheduler_wait(Scheduler *s)
{
    /* TODO: Wait for any children without blocking:
     *
     *  - Remove process from queues.
     *  - Update Process metrics.
     *  - Update Scheduler metrics.
     *
     **/

    pid_t pid;

    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0)
    {
        Process *found = queue_remove(&s->running, pid); // remove process from queues
        found->end_time = timestamp();                   // update process metrics: times
        queue_push(&s->finished, found);                 // update scheduler metric: add this process to the finished queue and this process's turnaround & response time
        s->total_turnaround_time = s->total_turnaround_time + (found->end_time - found->arrival_time);
        s->total_response_time = s->total_response_time + (found->start_time - found->arrival_time);
    }
}

/**
 * Handle SIGALRM by setting appropriate event.
 * @param   signum  Signal number (ignored).
 **/
void scheduler_handle_sigalrm(int signum)
{
    /* TODO: Add EVENT_TIMER to PQSHScheduler. */
    PQSHScheduler.event |= EVENT_TIMER;
}

/**
 * Handle SIGCHLD by setting appropriate event.
 * @param   signum  Signal number (ignored).
 **/
void scheduler_handle_sigchld(int signum)
{
    /* TODO: Add EVENT_CHILD to PQSHScheduler. */
    PQSHScheduler.event |= EVENT_CHILD;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */