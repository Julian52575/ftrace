/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** unit tests for elf_symbol_info struct
*/
#include "../includes/elf_symbol_info.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
/*
//              Symbol data
typedef struct symbol_data_s {
    const char *name;
    uint64_t local_addr;
    uint64_t global_addr;
    uint64_t global_end_addr;
} symbol_data_t;

//  dynstr & strtab
typedef struct elf_symbol_tables_s {
    const char *file_name;
    Elf64_Ehdr *header;
    char *dynstr_dup;
    char *strtab_dup;
    mygeneric_linked_list_handler_t *symbol_data_handler;
} elf_symbol_info_t;
*/

static void
test_getter(elf_symbol_info_t *esi)
{
    symbol_data_t *current = elf_symbol_info_get_symbol_data_by_local_addr(
        esi, 0x1289);

    assert(current != NULL);
    assert(strcmp(current->name, "main") == 0);
    current = elf_symbol_info_get_symbol_data_by_name(esi, "parse_symbols");
    assert(current != NULL);
    assert(current->local_addr == 0x15bf);
}

int main(void)
{
    proc_maps_int_t *map = malloc(sizeof(proc_maps_int_t));
    elf_symbol_info_t *esi = NULL;
    symbol_data_t *current = NULL;

    memset(map, '\0', sizeof(proc_maps_int_t));
    map->file_name = strdup("tests/my_nm.out");
    esi = elf_symbol_info_init(map);
    assert(esi != NULL);
    assert(strcmp(esi->file_name, "tests/my_nm.out") == 0);
    assert(esi->symbol_data_handler->element > 0);
    current = mygeneric_linked_list_handler_find(esi->symbol_data_handler,
        0x17f6)->data;
    assert(strcmp(current->name, "check_magic64") == 0);
    test_getter(esi);
    elf_symbol_info_destroy(esi);
    return 0;
}
