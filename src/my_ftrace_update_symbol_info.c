/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** update symbol info thanks to / proc / pid / maps
** Map list -> list of elf_symbol_info_t
*/
#include "../includes/elf_symbol_info.h"
#include "../includes/maps.h"

static void
reset_elf_symbol_info_handle(ftracer_t *ftracer)
{
    mygeneric_linked_list_t *tmp = ftracer->elf_symbol_info_handler->head;
    elf_symbol_info_t *current = NULL;

    for (; tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        elf_symbol_info_destroy(current);
    }
    mygeneric_linked_list_handler_destroy(ftracer->elf_symbol_info_handler,
        true, false);
    ftracer->elf_symbol_info_handler = mygeneric_linked_list_handler_init();
}

static void
parse_maps_file(ftracer_t *ftracer, proc_maps_int_t *map)
{
    elf_symbol_info_t *info = elf_symbol_info_init(map);
    mygeneric_linked_list_handler_add_node(ftracer->elf_symbol_info_handler,
        info, ftracer->elf_symbol_info_handler->element, 0);
}

void
free_maps_list(mygeneric_linked_list_handler_t *maps_handler)
{
    proc_maps_int_t *current = NULL;

    for (mygeneric_linked_list_t *tmp = maps_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        free(current->file_name);
    }
    mygeneric_linked_list_handler_destroy(maps_handler,
        true, true);
}

void
my_ftrace_update_symbol_info(ftracer_t *ftracer)
{
    mygeneric_linked_list_handler_t *maps_handler =
        get_maps_list(ftracer->child_pid);
    proc_maps_int_t *current = NULL;

    if (maps_handler == NULL)
        return;
    reset_elf_symbol_info_handle(ftracer);
    for (mygeneric_linked_list_t *tmp = maps_handler->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        parse_maps_file(ftracer, current);
    }
    free_maps_list(maps_handler);
    if (ftracer->settings.show_symbols == true) {
        my_ftrace_display_symbol_info(ftracer);
    }
}
