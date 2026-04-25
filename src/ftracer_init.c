/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** init ftracer struct
*/
#include "../includes/ftrace.h"
#include "../includes/lib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
typedef struct ftracer_s {
    char * const *command;
    char **env;
    void *elf_header;
    size_t elf_size;
} ftracer_t;
*/
static void *
free_return_null(ftracer_t *ftracer)
{
    mygeneric_linked_list_handler_destroy(
        ftracer->function_hierachy_handle, true, true);
    mygeneric_linked_list_handler_destroy(ftracer->elf_symbol_info_handler,
        true, true);
    free(ftracer);
    return NULL;
}

static int
init_elf_header(ftracer_t *ftracer)
{
    ftracer->elf_header = my_mapfile(ftracer->command[0],
        &(ftracer->elf_size));
    if (ftracer->elf_header == NULL) {
        perror("Mmap");
        return -1;
    }
    return 0;
}

static bool
parse_arguments(int ac, char *const *av, ftracer_t *ftracer)
{
    ftracer->settings.show_syscall = true;
    ftracer->settings.show_funcall = true;
    for (int i = 1; i < ac; i++) {
        if (ftracer->command == NULL && av[i][0] != '-') {
            ftracer->command = av + i;
            return true;
        }
        if (strcmp(av[i], "--no-syscall") == 0) {
            ftracer->settings.show_syscall = false;
            continue;
        }
        if (strcmp(av[i], "--no-function-call") == 0) {
            ftracer->settings.show_funcall = false;
            continue;
        }
        if (strcmp(av[i], "--show-rip") == 0) {
            ftracer->settings.show_rip = true;
            continue;
        }
        if (strcmp(av[i], "--show-opcode") == 0) {
            ftracer->settings.show_opcode = true;
            continue;
        }
        if (strcmp(av[i], "--show-registers") == 0) {
            ftracer->settings.show_registers = true;
            continue;
        }
        if (strcmp(av[i], "--show-symbols") == 0) {
            ftracer->settings.show_symbols = true;
            continue;
        }
        if (strcmp(av[i], "--no-exec") == 0) {
            ftracer->settings.set_limit = true;
            continue;
        }
        if ((strcmp(av[i], "--show-all-function-call") == 0)
        || (strcmp(av[i], "-afc") == 0)) {
            ftracer->settings.print_unknow_function = true;
            continue;
        }
        if (strcmp(av[i], "--refresh-symbols") == 0) {
            ftracer->settings.refresh_symbols = true;
            continue;
        }
        printf("Unknow option %s.\n", av[i]);
        return false;
    }
    if (ftracer->command == NULL) {
        printf("Error:\tNo program to trace.\n");
        return false;
    }
    return true;
}

ftracer_t *
ftracer_init(int ac, char *const *av, char **env)
{
    ftracer_t *ftracer = malloc(sizeof(ftracer_t));

    if (ftracer == NULL) {
        perror("Malloc");
        return NULL;
    }
    memset(ftracer, '\0', sizeof(ftracer_t));
    ftracer->function_hierachy_handle = mygeneric_linked_list_handler_init();
    if (ftracer->function_hierachy_handle == NULL)
        return free_return_null(ftracer);
    ftracer->elf_symbol_info_handler = mygeneric_linked_list_handler_init();
    if (ftracer->elf_symbol_info_handler == NULL)
        return free_return_null(ftracer);
    if (parse_arguments(ac, av, ftracer) == false)
        return free_return_null(ftracer);
    ftracer->env = env;
    if (init_elf_header(ftracer) == -1)
        return free_return_null(ftracer);
    return ftracer;
}

void
ftracer_destroy(ftracer_t *ftracer)
{
    if (ftracer->elf_symbol_info_handler)
        mygeneric_linked_list_handler_destroy(ftracer->elf_symbol_info_handler,
            true, true);
    if (ftracer->function_hierachy_handle)
        mygeneric_linked_list_handler_destroy(ftracer->function_hierachy_handle,
            true, true);
    free(ftracer);
}
