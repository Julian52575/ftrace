/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** display current syscall
*/
#include "../includes/ftrace.h"
#include "../includes/syscalls.h"
#include <stdint.h>
#include <sys/user.h>

static void
display_syscall_parameters(struct user_regs_struct *regs,
    const syscall_t *syscall)
{
    uint64_t param[6] = {regs->rdi, regs->rsi, regs->rdx, regs->rcx,
        regs->r8, regs->r9};

    printf(" (");
    for (int i = 0; i < syscall->nb_args; i++) {
        printf("0x%0lx", param[i]);
        if (i == syscall->nb_args - 1)
            break;
        printf(", ");
    }
    printf(")");
}

int
my_ftrace_display_syscall(struct user_regs_struct *regs)
{
    uint64_t current = regs->rax;

    if (current >= TABLE_SIZE) {
        printf("Unknow syscall:\t%lu.\n", current);
        return -1;
    }
    printf("Syscall %s", syscall_table[current].name);
    display_syscall_parameters(regs, &(syscall_table[current]));
    return 0;
}
