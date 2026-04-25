/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** display the current function call
*/
#include "../includes/ftrace.h"
#include "../includes/elf_symbol_info.h"
#include <elf.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/ptrace.h>
#include <sys/types.h>
//uint64_t sym_offset =
static void
add_function_to_hierachy(ftracer_t *ftracer, const char *name)
{
    mygeneric_linked_list_handler_add_node(ftracer->function_hierachy_handle,
        (void *) name, ftracer->function_hierachy_handle->element, 0);
}

static symbol_data_t *
retreive_symbol_name(ftracer_t *ftracer, uint64_t call_global_addr)
{
    mygeneric_linked_list_t *tmp = ftracer->elf_symbol_info_handler->head;
    elf_symbol_info_t *current = NULL;
    symbol_data_t *sdata = NULL;

    for (; tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        sdata = elf_symbol_info_get_symbol_data_by_global_addr(current,
            call_global_addr);
        if (sdata != NULL)
            return sdata;
    }
    return NULL;
}

void
my_ftrace_display_function_call(ftracer_t *ftracer,
    struct user_regs_struct *regs)
{
    uint64_t call_global_addr = regs->rip;
    symbol_data_t *sdata = NULL;
    const char *name = NULL;

    if (ftracer->settings.refresh_symbols == true)
        my_ftrace_update_symbol_info(ftracer);
    sdata = retreive_symbol_name(ftracer, call_global_addr);
    if (sdata == NULL) {
        if (ftracer->settings.print_unknow_function == false)
            return;
        name = "???";
        add_function_to_hierachy(ftracer, NULL);
    } else {
        name = sdata->name;
        add_function_to_hierachy(ftracer, name);
    }
    printf("Entering function %s at 0x%0lx\n", name, call_global_addr);
}
