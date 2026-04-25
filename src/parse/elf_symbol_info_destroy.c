/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** destroy elf symbol info struct
*/
#include "../../includes/elf_symbol_info.h"
#include <stdlib.h>
#include <sys/mman.h>

void
elf_symbol_info_destroy(elf_symbol_info_t *esi)
{
    if (esi == NULL)
        return;
    free((char *) esi->file_name);
    mygeneric_linked_list_handler_destroy(esi->symbol_data_handler,
        true, true);
    if (esi->header != NULL)
        munmap(esi->header, esi->header_len);
    free(esi);
}
