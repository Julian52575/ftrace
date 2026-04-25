/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** finder for XXstrtab
*/
#include "../includes/ftrace.h"
#include <elf.h>

const char *
find_shstrtab_section64(void *data)
{
    Elf64_Shdr *string_tab_header = find_shstrtab_header64(data);

    if (string_tab_header == NULL)
        return NULL;
    return (data + string_tab_header->sh_offset);
}

const char *
find_strtab_section64(void *data)
{
    Elf64_Shdr *strtab_header = find_section_header_by_name64(data, ".strtab");

    if (strtab_header == NULL)
        return NULL;
    return data + strtab_header->sh_offset;
}

Elf64_Sym *
find_symtab_section64(void *head)
{
    Elf64_Shdr *symtab_header =
        find_section_header_by_name64(head, ".symtab");

    if (symtab_header == NULL)
        return NULL;
    return head + symtab_header->sh_offset;
}
