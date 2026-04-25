/*
** EPITECH PROJECT, 2024
** my teams
** File description:
** that not the my teams
*/
#include "../includes/ftrace.h"

int
ptrace_get_registers(ftracer_t *ftracer, struct user_regs_struct *regs)
{
    if (ptrace(PTRACE_GETREGS, ftracer->child_pid, 0, regs) < 0) {
        perror("ptrace");
        return -1;
    }
    return 0;
}
