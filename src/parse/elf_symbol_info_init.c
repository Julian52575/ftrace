/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** init elf_symbol_info struct
*/
#include "../../includes/elf_symbol_info.h"
#include "../../includes/lib.h"
#include <elf.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include <sys/mman.h>

static void
update_header(const char *file_name, elf_symbol_info_t *esi)
{
    size_t len = 0;
    Elf64_Ehdr *header = (Elf64_Ehdr *) my_mapfile(file_name, &len);

    if (header == NULL || len == 0) {
        perror("Mmap");
        return;
    }
    esi->header = header;
    esi->header_len = len;
}

/*
static void
test_shndx_header(elf_symbol_info_t *esi,
    symbol_data_t *data, Elf64_Sym *symbol)
{
    Elf64_Shdr *header = ((void *) esi->header) + symbol->st_shndx;

    printf("Symbol _%s_ has shndx _%u_\n", data->name, symbol->st_shndx); //

    printf("Associated section size: 0x%lx\n", header->sh_size);
    printf("Addr of first byte: 0x%016lx\n", header->sh_addr);
    printf("Offset of section: 0x%016lx\n", header->sh_offset);
    printf("type %u:\t", header->sh_type);
    if (header->sh_type & SHT_SYMTAB) {
        printf("Header of a SHT_SYMTAB section.\n");
        //  Basically, loop back to the .symtab section I already parsed
    }
    else if (header->sh_type & SHT_RELA)
        printf("Header of a SHT_RELA section.\n");
    else if (header->sh_type & SHT_DYNSYM)
        printf("Header of a SHT_DYNSYM section.\n");
    else
        printf("idk\n");
}*/

static void
add_symbol_to_list(elf_symbol_info_t *esi,
    Elf64_Sym *symbol, const char *strtab)
{
    symbol_data_t *data = NULL;

    if (symbol == NULL || ELF64_ST_TYPE(symbol->st_info) != STT_FUNC)
        return;
    data = malloc(sizeof(symbol_data_t));
    if (data == NULL)
        return;
    memset(data, '\0', sizeof(symbol_data_t));
    data->local_addr = symbol->st_value;
    data->global_addr = esi->start_address - esi->offset + data->local_addr;
    data->name = strdup(&(strtab[symbol->st_name]));
    data->symbol_size = symbol->st_size;
    mygeneric_linked_list_handler_add_node(esi->symbol_data_handler,
        data, data->local_addr, 0);
}

static void
update_dynsym_symbols(elf_symbol_info_t *esi)
{
    Elf64_Shdr *dynsym_header = find_section_header_by_name64(esi->header,
        ".dynsym");
    Elf64_Shdr *dynstr_header = find_section_header_by_name64(esi->header,
        ".dynstr");
    const char *dynstr = ((void *) esi->header) + dynstr_header->sh_offset;
    size_t nb_of_dyn = dynsym_header->sh_size / sizeof(Elf64_Sym);
    Elf64_Sym *current = ((void *) esi->header) + dynsym_header->sh_offset;

    if (dynsym_header == NULL) {
        fprintf(stderr, "Warning:\t \
            Cannot find section \'.dynsym\' for %s.\n", esi->file_name);
        return;
    } else if (dynstr_header == NULL) {
        fprintf(stderr, "Warning:\t \
            Cannot find section \'.dynstr\' for %s.\n", esi->file_name);
        return;
    }
    current += 1;
    for (size_t i = 1; i < nb_of_dyn; i++) {
        add_symbol_to_list(esi, current, dynstr);
        current += 1;
    }
}

static void
update_symtab_symbols(elf_symbol_info_t *esi)
{
    Elf64_Shdr *symtab_header =
        find_section_header_by_name64(esi->header, ".symtab");
    const char *strtab = find_strtab_section64(esi->header);
    Elf64_Sym *current = NULL;
    size_t nb_of_sym_header = 0;

    if (symtab_header == NULL) {
        fprintf(stderr, "Warning:\t \
            Cannot find section \'.symtab\' for %s.\n", esi->file_name);
        return;
    } else if (strtab == NULL) {
        fprintf(stderr, "Warning:\t \
            Cannot find \'.strtab\' for %s.\n", esi->file_name);
        return;
    }
    current =(((void *) esi->header) + symtab_header->sh_offset);
    nb_of_sym_header = symtab_header->sh_size / sizeof(Elf64_Sym);
    if (symtab_header == NULL || strtab == NULL)
        return;
    current += 1;
    for (size_t i = 1; i < nb_of_sym_header; i++) {
        add_symbol_to_list(esi, current, strtab);
        current += 1;
    }
}

elf_symbol_info_t *
elf_symbol_info_init(proc_maps_int_t *map)
{
    elf_symbol_info_t *esi = malloc(sizeof(elf_symbol_info_t));

    if (esi == NULL) {
        perror("Malloc");
        return NULL;
    }
    memset(esi, '\0', sizeof(elf_symbol_info_t));
    esi->file_name = strdup(map->file_name);
    esi->start_address = map->start_address;
    esi->end_address = map->end_address;
    esi->offset = map->offset;
    update_header(map->file_name, esi);
    esi->symbol_data_handler = mygeneric_linked_list_handler_init();
    if (esi->symbol_data_handler == NULL) {
        free(esi);
        return NULL;
    }
    if (esi->header == NULL)
        return NULL;
    update_dynsym_symbols(esi);
    update_symtab_symbols(esi);
    return esi;
}
