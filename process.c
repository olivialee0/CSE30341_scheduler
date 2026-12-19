/* process.c: PQSH Process */

#include "pqsh/utils.h"
#include "pqsh/process.h"
#include "pqsh/timestamp.h"

#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

/**
 * Create new process structure given command.
 * @param   command     String with command to execute.
 * @return  Pointer to new process structure
 **/
Process *process_create(const char *command)
{
    /* TODO: Implement */
    Process *process = malloc(sizeof(Process));

    if (process == NULL)
    {
        free(process);
        return NULL;
    }

    strcpy(process->command, command);
    process->pid = 0;
    process->arrival_time = timestamp();
    process->start_time = 0;
    process->end_time = 0;

    process->next = NULL;

    return process;
}

/**
 * Start process by forking and executing the command.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not starting the process was successful
 **/
bool process_start(Process *p)
{
    /* TODO: Implement */
    pid_t pid = fork();
    p->pid = pid;

    if (p->pid < 0)
    {
        return false;
    }
    else if (p->pid == 0)
    {
        char *argv[MAX_ARGUMENTS] = {0};
        int i = 0;

        for (char *token = strtok((p->command), " "); token; token = strtok(NULL, " "))
        {
            argv[i++] = token;
        }

        execvp(argv[0], argv); // file to run, argument for that file
        exit(EXIT_FAILURE);
    }
    else
    {
        p->start_time = timestamp(); // update timestamp
    }

    return true;
}

/**
 * Pause process by sending it the appropriate signal.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not sending the signal was successful.
 **/
bool process_pause(Process *p)
{
    /* TODO: Implement */
    if (!kill(p->pid, SIGSTOP))
    {
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * Resume process by sending it the appropriate signal.
 * @param   p           Pointer to Process structure.
 * @return  Whether or not sending the signal was successful.
 **/
bool process_resume(Process *p)
{
    /* TODO: Implement */
    if (!kill(p->pid, SIGCONT))
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */