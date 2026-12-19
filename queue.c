/* queue.c: PQSH Queue */

#include "pqsh/utils.h"
#include "pqsh/queue.h"

#include <assert.h>

/**
 * Push process to back of queue.
 * @param q     Pointer to Queue structure.
 **/
void queue_push(Queue *q, Process *p)
{
    /* TODO: Implement */

    // push when empty
    if (q->head == NULL)
    {
        q->head = p; // head is that process
        q->tail = p; // tail is also that process
    }

    // push when not empty
    else
    {
        q->tail->next = p; // connect
        q->tail = p;
    }

    p->next = NULL; // next pointer of this process is pointing to NULL
    q->size++;      // increase the size of the queue
}

/**
 * Pop process from front of queue.
 * @param q     Pointer to Queue structure.
 * @return  Process from front of queue.
 **/
Process *queue_pop(Queue *q)
{
    /* TODO: Implement */

    // if queue is empty
    if (q->head == NULL)
    {
        return NULL;
    }

    Process *p_pop = q->head;

    q->head = q->head->next; // the new head is the next process of this process
    q->size--;
    p_pop->next = NULL; // detaching p_pop from its neighbor node

    if (q->head == NULL)
    { // if there was only one node
        q->tail = NULL;
    }

    return p_pop;
}

/**
 * Remove and return process with specified pid.
 * @param q     Pointer to Queue structure.
 * @param pid   Pid of process to return.
 * @return  Process from Queue with specified pid.
 **/
Process *queue_remove(Queue *q, pid_t pid)
{
    /* TODO: Implement */

    Process *p_curr;
    Process *p_next;
    Process *p_pid;

    // if queue is empty
    if (q->head == NULL)
    {
        return q->head;
    }

    p_curr = q->head;       // current pointer that will connect to the pop node's next
    p_next = q->head->next; // next pointer that will traverse and land at the pop node

    // if first node is the node we want to find
    if (p_curr->pid == pid)
    {
        q->head = p_next;
        p_curr->next = NULL;
        q->size--;
        if (q->head == NULL)
        {
            q->tail = NULL;
        }
        return p_curr;
    }

    for (int i = 0; i < q->size - 1; i++)
    {
        if (p_next->pid == pid)
        {
            p_pid = p_next;              // found. save it to return
            p_curr->next = p_next->next; // connect current to the node after the pop node
            p_next->next = NULL;         // detach the pop node (popped)
            if (p_curr->next == NULL)
            { // if it was the last node
                q->tail = p_curr;
            }
            q->size--;
            return p_pid;
        }
        // to the next process in the queue
        p_curr = p_curr->next;
        p_next = p_next->next;
    }

    return NULL;
}

/**
 * Dump the contents of the Queue to the specified stream.
 * @param q     Queue structure.
 * @param fs    Output file stream.
 **/
void queue_dump(Queue *q, FILE *fs)
{
    fprintf(fs, "%9s %-30s %-13s %-13s %-13s\n",
            "PID", "COMMAND", "ARRIVAL", "START", "END");
    /* TODO: Display information for each item in Queue. */
    Process *p = q->head;
    while (p != NULL)
    {
        char pid[BUFSIZ];
        snprintf(pid, sizeof(pid), "%d", p->pid);
        char arrival[BUFSIZ];
        snprintf(arrival, sizeof(arrival), "%.2f", p->arrival_time);
        char start[BUFSIZ];
        snprintf(start, sizeof(start), "%.2f", p->start_time);
        char end[BUFSIZ];
        snprintf(end, sizeof(end), "%.2f", p->end_time);

        fprintf(fs, "%9s %-30s %-13s %-13s %-13s\n", pid, p->command, arrival, start, end);
        p = p->next;
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */