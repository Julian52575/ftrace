/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** manage the settings
*/
#include "../includes/ftrace.h"
#include <sys/user.h>

static void
ftracer_display_rip(ftracer_t *ftracer, struct user_regs_struct *regs)
{
    int64_t diff = regs->rip - ftracer->last_rip;

    printf("Re-Extended Instruction Pointer 0x%016llx. (", regs->rip);
    if (diff >= 0)
        printf("+");
    if (diff < 0) {
        printf("-");
        diff *= -1;
    }
    printf("%#lx)\n", diff);
    ftracer->last_rip = regs->rip;
}

void
my_ftrace_manage_settings(ftracer_t *ftracer, struct user_regs_struct *regs)
{
    if (ftracer->settings.show_rip == true)
        ftracer_display_rip(ftracer, regs);
    if (ftracer->settings.show_registers == true)
        user_regs_struct_dump(regs);
}
