/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** get a symbol name from it's addr
*/
#include "../includes/ftrace.h"
#include <elf.h>
#include <stdint.h>

const char *
find_symbol_name_from_addr64(void *start, Elf64_Addr addr)
{
    Elf64_Shdr *symtab_header =
        find_section_header_by_name64(start, ".symtab");
    const char *strtab = find_strtab_section64(start);
    Elf64_Sym *current = start + symtab_header->sh_offset;
    size_t nb_of_sym_header = symtab_header->sh_size / sizeof(Elf64_Sym);

    if (symtab_header == NULL || strtab == NULL) {
        return NULL;
    }
    current += 1;
    for (size_t i = 0; i < nb_of_sym_header; i++) {
        if (current->st_value == addr)
            return &(strtab[current->st_name]);
        current += 1;
    }
    return NULL;
}
