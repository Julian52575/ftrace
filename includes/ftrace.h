/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** header
*/
#pragma once
#include "const.h"
#include "../mygeneric_linked/includes/mygeneric_linked_list.h"
#include <elf.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/reg.h>
#include <sys/user.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

static const char usage[] =
"USAGE: ftrace <options> <command>\nAVAILABLE OPTIONS: \
\n\t--no-function-call\tdisable function loging \
\n\t--no-syscall\t\tdisable syscall loging \
\n\t--no-exec\t\tdisable child's program execution\n \
\n\t--show-rip\t\tenable rip loging \
\n\t--show-registers\tenable registers loging \
\n\t--show-opcode\t\tenable opcode login \
\n\t--show-symbols\t\tenable symbol loging\n \
\n\t--refresh-symbols\trefresh the symbol list whenever a function is being called\n \
\n\t--show-all-function-call\n\t-afc\t\t\tshow unknow function call\n";

//  Elf Finder
Elf64_Shdr *
find_section_header64(void *data);
Elf64_Shdr *
find_shstrtab_header64(void *data);
Elf64_Shdr *
find_section_header_by_name64(void *data, const char *name);

const char *
find_shstrtab_section64(void *head);
const char *
find_strtab_section64(void *head);
Elf64_Sym *
find_symtab_section64(void *head);

const char *
find_symbol_name_from_addr64(void *start, Elf64_Addr addr);

//              Ftracer
enum ftracer_status {
    FTRACER_STATUS_NOTHING,
    FTRACER_STATUS_LOOK_FOR_RETURN_VALUE,
    FTRACER_STATUS_LOOK_FOR_FUNCTION_NAME
};

typedef struct ftrace_settings_s {
    bool show_syscall;
    bool show_funcall;
    bool show_rip;
    bool show_opcode;
    bool show_registers;
    bool show_symbols;
    bool set_limit;
    uint64_t max_instruction;
    bool refresh_symbols;
    bool print_unknow_function;
} ftrace_settings_t;
typedef struct ftracer_s {
    ftrace_settings_t settings;
    //  holds elf_symbol_info_t in data field
    mygeneric_linked_list_handler_t *elf_symbol_info_handler;

    char *const *command;
    char **env;
    void *elf_header;
    size_t elf_size;
    pid_t child_pid;
    uint64_t start_address;
    uint64_t last_rip;
    enum ftracer_status status;

    //  Hold the function name as a const char *
    //      in the data field of each node
    mygeneric_linked_list_handler_t *function_hierachy_handle;
} ftracer_t;

ftracer_t *
ftracer_init(int ac, char *const *av, char **env);
void
ftracer_destroy(ftracer_t *ftracer);

int
my_ftrace(ftracer_t *ftracer);

//  Check
void
my_ftrace_check_current_opcode(ftracer_t *ftracer,
    struct user_regs_struct *regs);

//  Display
void
my_ftrace_display_function_call(ftracer_t *ftracer,
    struct user_regs_struct *regs);
void
my_ftrace_display_function_return(ftracer_t *ftracer);
int
my_ftrace_display_syscall(struct user_regs_struct *regs);
void
my_ftrace_display_return_value(struct user_regs_struct *regs);
void
my_ftrace_manage_settings(ftracer_t *ftracer, struct user_regs_struct *regs);
void
my_ftrace_display_symbol_info(ftracer_t *ftracer);

void
my_ftrace_update_symbol_info(ftracer_t *ftracer);

void
ptrace_loop(ftracer_t *ftracer);
int
ptrace_get_registers(ftracer_t *ftracer, struct user_regs_struct *regs);

void
user_regs_struct_dump(struct user_regs_struct *regs);
