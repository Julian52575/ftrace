/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** const value for ftrace
*/

#ifndef FTRACE_CONST
    #define FTRACE_CONST
    #include <stdint.h>
static const uint8_t x86_64_call_opcode = 0xe8;
static const uint16_t x86_64_endbr64_opcode = 0xF30F;

static const uint16_t x86_64_syscall_opcode = 0x050F;
static const uint8_t x86_64_return_opcode = 0xc3;

#endif
