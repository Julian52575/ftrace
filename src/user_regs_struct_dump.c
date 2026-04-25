/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** dump all the registers in user_regs_struct
*/
#include <sys/user.h>
#include <stdio.h>

static void
dump_param_regs(struct user_regs_struct *regs)
{
    printf("Registers reseved for parameters:\n");
    printf("\tRDI:\t0x%0llx\n", regs->rdi);
    printf("\tRSI:\t0x%0llx\n", regs->rsi);
    printf("\tRDX:\t0x%0llx\n", regs->rdx);
    printf("\tRCX:\t0x%0llx\n", regs->rcx);
    printf("\tR8:\t0x%0llx\n", regs->r8);
    printf("\tR9:\t0x%0llx\n", regs->r9);
}

void
user_regs_struct_dump(struct user_regs_struct *regs)
{
    dump_param_regs(regs);
    printf("General purpose registers:\n");
    printf("\tRAX Return value & syscall:\t0x%0llx\n", regs->rax);
    printf("\tRSP Stack Pointer:\t0x%0llx\n", regs->rsp);
    printf("\tRBP Frame Pointer:\t0x%0llx\n", regs->rbp);
    printf("\n");
}
