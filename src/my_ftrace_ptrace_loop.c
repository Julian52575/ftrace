/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** PTrace loop the child's pid
*/
#include "../includes/ftrace.h"
#include "../includes/syscalls.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/user.h>

static bool
check_running(int status)
{
    if (WIFEXITED(status))
        return false;
    return true;
}

static int
get_status_regs(ftracer_t *ftracer,
    int *status, struct user_regs_struct *regs)
{
    if (waitpid(ftracer->child_pid, status, 0) < 0)
        return -1;
    if (!WIFSTOPPED(*status))
        return 0;
    if (ptrace_get_registers(ftracer, regs) == -1)
        return -1;
    return 0;
}

static void
manage_ftracer_status(ftracer_t *ftracer, struct user_regs_struct *regs)
{
    if (ftracer->status == FTRACER_STATUS_NOTHING)
        return;
    if (ftracer->status == FTRACER_STATUS_LOOK_FOR_RETURN_VALUE)
        my_ftrace_display_return_value(regs);
    if (ftracer->status == FTRACER_STATUS_LOOK_FOR_FUNCTION_NAME)
        my_ftrace_display_function_call(ftracer, regs);
    ftracer->status = FTRACER_STATUS_NOTHING;
}

//  PTrace the child's process and check the symbol
void
ptrace_loop(ftracer_t *ftracer)
{
    int pid_status = 0;
    struct user_regs_struct regs = {0};

    do {
        if (ftracer->settings.set_limit == true
        && ftracer->settings.max_instruction == 0)
            break;
        if (get_status_regs(ftracer, &pid_status, &regs) == -1)
            break;
        if (!WIFSTOPPED(pid_status))
            continue;
        my_ftrace_manage_settings(ftracer, &regs);
        manage_ftracer_status(ftracer, &regs);
        my_ftrace_check_current_opcode(ftracer, &regs);
        if (ptrace(PTRACE_SINGLESTEP, ftracer->child_pid, 0, 0) < 0) {
            perror("ptrace");
            break;
        }
        ftracer->settings.max_instruction -= 1;
    } while (check_running(pid_status) == true);
}
