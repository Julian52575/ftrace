/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** get symbol_data by name
*/
#include "../../includes/elf_symbol_info.h"

symbol_data_t *
elf_symbol_info_get_symbol_data_by_name(elf_symbol_info_t *esi,
    const char *name)
{
    symbol_data_t *current = NULL;

    if (esi == NULL)
        return NULL;
    for (mygeneric_linked_list_t *tmp = esi->symbol_data_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        if (strcmp(name, current->name) == 0)
            return current;
    }
    return NULL;
}

symbol_data_t *
elf_symbol_info_get_symbol_data_by_global_addr(elf_symbol_info_t *esi,
    uint64_t addr)
{
    symbol_data_t *current = NULL;

    if (esi == NULL)
        return NULL;
    for (mygeneric_linked_list_t *tmp = esi->symbol_data_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        if (current->global_addr <= addr && addr <= current->global_addr)
            return current;
    }
    return NULL;
}

symbol_data_t *
elf_symbol_info_get_symbol_data_by_local_addr(elf_symbol_info_t *esi,
    uint64_t local_addr)
{
    symbol_data_t *current = NULL;

    if (esi == NULL)
        return NULL;
    for (mygeneric_linked_list_t *tmp = esi->symbol_data_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        if (current->local_addr == local_addr)
            return current;
    }
    return NULL;
}
