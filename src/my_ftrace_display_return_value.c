/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** display the return value
*/
#include "../includes/ftrace.h"

void
my_ftrace_display_return_value(struct user_regs_struct *regs)
{
    printf(" = 0x%0llx\n", regs->rax);
}
