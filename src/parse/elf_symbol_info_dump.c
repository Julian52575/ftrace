/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** dump all the symbols in elf symbol struct
*/
#include "../../includes/elf_symbol_info.h"

void
elf_symbol_info_dump(elf_symbol_info_t *esi)
{
    symbol_data_t *current = NULL;

    for (mygeneric_linked_list_t *tmp = esi->symbol_data_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        printf("Symbol %s at local address 0x%0lx.\n",
            current->name, current->local_addr);
    }
}
