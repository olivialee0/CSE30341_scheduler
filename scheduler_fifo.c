/* scheduler_fifo.c: PQSH FIFO Scheduler */

#include "pqsh/utils.h"
#include "pqsh/scheduler.h"

#include <assert.h>

/**
 * Schedule next process using fifo policy:
 *
 *  As long as we have less running processes than our number of CPUS and
 *  there are waiting processes, then we should move a process from the
 *  waiting queue to the running queue.
 *
 * @param   s       Scheduler structure
 **/
void scheduler_fifo(Scheduler *s)
{
    /* TODO: Implement FIFO Policy */
    while (s->running.size < s->cores && s->waiting.size)
    {
        Process *p = queue_pop(&s->waiting); // pop the head process of waiting queue

        if (!p)
        {
            break;
        }

        if (!process_start(p))
        {
            continue;
        };

        queue_push(&s->running, p); // first one in the waiting queue to running queue
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */