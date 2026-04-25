/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** main function
*/
#include "../includes/ftrace.h"
#include <stdio.h>
#include <unistd.h>

//  Simply run the provided file
static void
my_ftrace_child(ftracer_t *ftracer)
{
    if (ptrace(PT_TRACE_ME) < 0) {
        perror("PTrace");
        return;
    }
    execve(ftracer->command[0], &(ftracer->command[1]), ftracer->env);
    ftracer_destroy(ftracer);
}

static void
my_ftrace_parent(ftracer_t *ftracer)
{
    struct user_regs_struct regs;

    sleep(1);
    if (ptrace_get_registers(ftracer, &regs) == -1)
        exit(84);
    ftracer->start_address = regs.rip;
    ftracer->last_rip = regs.rip;
    my_ftrace_update_symbol_info(ftracer);
    ptrace_loop(ftracer);
    ftracer_destroy(ftracer);
}

int
my_ftrace(ftracer_t *ftracer)
{
    ftracer->child_pid = fork();
    if (ftracer->child_pid < 0) {
        perror("fork");
        return -1;
    }
    if (ftracer->child_pid == 0) {
        my_ftrace_child(ftracer);
        return 0;
    } else {
        my_ftrace_parent(ftracer);
        return 0;
    }
    return -1;
}
