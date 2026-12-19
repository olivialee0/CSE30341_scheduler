/* pqsh.c: Process Queue Shell */

#include "pqsh/utils.h"
#include "pqsh/options.h"
#include "pqsh/scheduler.h"

#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/time.h>

/* Global Variables */

extern Scheduler PQSHScheduler;

/* Help Message */

void help()
{
    printf("Commands:\n");
    printf("  add    command    Add command to waiting queue.\n");
    printf("  status [queue]    Display status of specified queue (default is all).\n");
    printf("  help              Display help message.\n");
    printf("  exit|quit         Exit shell.\n");
}

/* Main Execution */

int main(int argc, char *argv[])
{
    Scheduler *s = &PQSHScheduler;

    /* TODO: Parse command line options */
    if (!parse_command_line_options(argc, argv, s))
    {
        exit(EXIT_FAILURE);
    }

    /* TODO: Register signal handlers */
    struct sigaction sigalrm_action = {.sa_handler = scheduler_handle_sigalrm};
    if (sigaction(SIGALRM, &sigalrm_action, NULL) < 0)
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    struct sigaction sigchld_action = {.sa_handler = scheduler_handle_sigchld};
    if (sigaction(SIGCHLD, &sigchld_action, NULL) < 0)
    {
        perror("sigchld");
        exit(EXIT_FAILURE);
    }

    /* TODO: Start timer interrupt */
    struct itimerval interval = {
        .it_interval = {.tv_sec = 0, .tv_usec = s->timeout},
        .it_value = {.tv_sec = 0, .tv_usec = s->timeout},
    };

    if (setitimer(ITIMER_REAL, &interval, NULL) < 0)
    { // implement the timer interrupt
        perror("interrupt");
        exit(EXIT_FAILURE);
    }

    /* TODO: Process shell commands */
    while (!feof(stdin))
    {
        char command[BUFSIZ] = "";
        char argument[BUFSIZ] = "";

        printf("\nPQSH> ");

        while (!fgets(command, BUFSIZ, stdin) && !feof(stdin))
        {
            /* TODO: Check events */
            if (s->event & EVENT_CHILD)
            {
                scheduler_wait(s);
            }
            if (s->event & EVENT_TIMER)
            {
                scheduler_next(s);
            }
            s->event = EVENT_INPUT; // input as in 'user action '.
        }

        chomp(command); // remove newline

        if (streq(command, "help"))
        {
            help();
        }
        else if (streq(command, "exit") || streq(command, "quit"))
        {
            break;
        }
        else if (sscanf(command, "add %[^\t\n]", argument) == 1)
        {
            /* TODO: Handle add command */
            scheduler_add(s, argument);
        }
        else if (streq(command, "status") || sscanf(command, "status %[^\t\n]", argument) == 1)
        {
            /* TODO: Handle status command */
            int i = 0;
            if (!strcmp(argument, "running"))
            {
                i |= RUNNING;
            }

            if (!strcmp(argument, "waiting"))
            {
                i |= WAITING;
            }

            if (!strcmp(argument, "finished"))
            {
                i |= FINISHED;
            }
            scheduler_status(s, i);
        }
        else if (strlen(command))
        {
            printf("Unknown command: %s\n", command);
        }
    }

    return EXIT_SUCCESS;
}

/* vim: set expandtab sts=4 sw=4 ts=8 ft=c: */