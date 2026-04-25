/*
** EPITECH PROJECT, 2024
** objdump
** File description:
** find shstrtab section
*/
#include "../includes/ftrace.h"

Elf64_Shdr *
find_section_header64(void *data)
{
    Elf64_Ehdr *head = (Elf64_Ehdr *) data;

    return (Elf64_Shdr *) (data + head->e_shoff) + 1;
}

Elf64_Shdr *
find_shstrtab_header64(void *data)
{
    Elf64_Ehdr *head = NULL;
    Elf64_Shdr *string_table_header = NULL;

    if (data == NULL)
        return NULL;
    head = (Elf64_Ehdr *) data;
    if (head->e_shoff == 0)
        return NULL;
    string_table_header =
        ((data + head->e_shoff) + (head->e_shentsize * head->e_shstrndx));
    if (string_table_header->sh_type == SHT_NOBITS)
        return NULL;
    return string_table_header;
}

Elf64_Shdr *
find_section_header_by_name64(void *data, const char *name)
{
    Elf64_Ehdr *head = (Elf64_Ehdr *) data;
    const char *shstrtab = find_shstrtab_section64(data);
    Elf64_Shdr *current = find_section_header64(data);

    for (uint16_t i = 0; i < head->e_shnum; i++) {
        if (strcmp(&(shstrtab[current->sh_name]), name) == 0)
            return current;
        current += 1;
    }
    return NULL;
}
