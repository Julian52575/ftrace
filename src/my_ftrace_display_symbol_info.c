/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** display all the symbols info
*/
#include "../includes/ftrace.h"
#include "../includes/elf_symbol_info.h"

static void
parse_symbol_data(elf_symbol_info_t *info)
{
    mygeneric_linked_list_t *tmp = info->symbol_data_handler->head;
    symbol_data_t *current = NULL;

    if (tmp == NULL) {
        printf("\tNo symbol loaded...\n");
        return;
    }
    for (; tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        printf("\t%s\n\t\t0x%016lx->\t0x%016lx (local 0x%0lx) (size 0x%0lx).\n",
            current->name, current->global_addr,
            current->global_addr + current->symbol_size, current->local_addr,
            current->symbol_size);
    }
}

static void
parse_elf_symbol_info(ftracer_t *ftracer)
{
    elf_symbol_info_t *current = NULL;
    mygeneric_linked_list_t *tmp = ftracer->elf_symbol_info_handler->head;

    for (; tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        printf("%s at address 0x%016lx->0x%016lx (offset 0x%0lx) :\n",
            current->file_name,
            current->start_address, current->end_address,
            current->offset);
        parse_symbol_data(current);
    }
}

void
my_ftrace_display_symbol_info(ftracer_t *ftracer)
{
    if (ftracer->elf_symbol_info_handler->element == 0) {
        printf("No symbol loaded.\n");
        return;
    }
    parse_elf_symbol_info(ftracer);
    printf("\n");
}
