/* scheduler_rdrn.c: PQSH Round Robin Scheduler */

#include "pqsh/utils.h"
#include "pqsh/scheduler.h"

#include <assert.h>

/**
 * Schedule next process using round robin policy:
 *
 *  1. If there no waiting processes, then do nothing.
 *
 *  2. Move one process from front of running queue and place in back of
 *  waiting queue.
 *
 *  3. Move one process from front of waiting queue and place in back of
 *  running queue.
 *
 * @param   s       Scheduler structure
 **/
void scheduler_rdrn(Scheduler *s)
{
    /* TODO: Implement Round Robin Policy */

    if (s->running.size == s->cores)
    { // maxed out the CPU core spots
        Process *running_front = queue_pop(&s->running);
        process_pause(running_front);
        queue_push(&s->waiting, running_front);
    }

    while (s->running.size < s->cores && s->waiting.size > 0)
    {
        Process *waiting_front = queue_pop(&s->waiting);
        if (waiting_front->pid == 0)
        { // pid == 0 means it is newly created (never paused before)
            process_start(waiting_front);
        }
        else
        {
            process_resume(waiting_front); // waiting_front is the old one. start the old one
        }
        queue_push(&s->running, waiting_front);
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */