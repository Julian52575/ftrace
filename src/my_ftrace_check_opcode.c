/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** check the current opcode
*/
#include "../includes/ftrace.h"
#include <stdint.h>
#include <sys/user.h>

static void
check_syscall(ftracer_t *ftracer, struct user_regs_struct *regs,
    uint64_t opcode)
{
    if ((uint16_t) opcode == x86_64_syscall_opcode) {
        if (my_ftrace_display_syscall(regs) != -1)
            ftracer->status = FTRACER_STATUS_LOOK_FOR_RETURN_VALUE;
    }
}

static void
display_opcode(uint64_t opcode)
{
    uint8_t *it = (uint8_t *) &opcode;

    printf("Opcode 0x%02x%02x ", it[0], it[1]);
    for (int i = 2; i < 8; i++) {
        printf("0x%02x", it[i]);
        if (i < 7) {
            printf(", ");
        }
    }
    printf("...\n");
}

void
my_ftrace_check_current_opcode(ftracer_t *ftracer,
    struct user_regs_struct *regs)
{
    uint64_t opcode = ptrace(PTRACE_PEEKTEXT, ftracer->child_pid,
        regs->rip, 0);

    ftracer->status = FTRACER_STATUS_NOTHING;
    if (ftracer->settings.show_opcode == true) {
        display_opcode(opcode);
    }
    if (ftracer->settings.show_syscall == true) {
        check_syscall(ftracer, regs, opcode);
    }
    if (ftracer->settings.show_funcall == true) {
        if (((uint8_t) opcode) == x86_64_call_opcode) {
            ftracer->status = FTRACER_STATUS_LOOK_FOR_FUNCTION_NAME;
        }
        if (((uint8_t) opcode) == x86_64_return_opcode) {
            my_ftrace_display_function_return(ftracer);
        }
    }
}
