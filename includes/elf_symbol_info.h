/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** struct holding all symbol info for a given filename
*/
#pragma once
#include "../mygeneric_linked/includes/mygeneric_linked_list.h"
#include "ftrace.h"
#include "maps.h"
#include <elf.h>
#include <stdint.h>
#include <sys/types.h>

//              Symbol data
typedef struct symbol_data_s {
    const char *name;
    uint64_t local_addr;
    uint64_t global_addr;
    uint64_t symbol_size;
} symbol_data_t;

//  dynstr & strtab
typedef struct elf_symbol_tables_s {
    const char *file_name;
    uint64_t start_address;
    uint64_t end_address;
    uint64_t offset;
    Elf64_Ehdr *header;
    uint64_t header_len;
    mygeneric_linked_list_handler_t *symbol_data_handler;
} elf_symbol_info_t;

elf_symbol_info_t *
elf_symbol_info_init(proc_maps_int_t *map);

void
elf_symbol_info_destroy(elf_symbol_info_t *esi);

void
elf_symbol_info_dump(elf_symbol_info_t *esi);

//  Getter
symbol_data_t *
elf_symbol_info_get_symbol_data_by_local_addr(elf_symbol_info_t *esi,
    uint64_t local_addr);
symbol_data_t *
elf_symbol_info_get_symbol_data_by_global_addr(elf_symbol_info_t *esi,
    uint64_t addr);
symbol_data_t *
elf_symbol_info_get_symbol_data_by_name(elf_symbol_info_t *esi,
    const char *name);
