/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** / proc / pid / maps ==>> gen linked of proc_maps_int_t
** start-end aces offset dev:ice inode \t\t/usr/bin/cat
*/
#include "../../includes/maps.h"
#include "../../includes/lib.h"
#include <elf.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

static char *
concat_3_string(const char *first, const char *second, const char *third,
    size_t *len)
{
    char *full_path = NULL;
    size_t len1 = strlen(first);
    size_t len2 = strlen(second);
    size_t len3 = strlen(third);

    *len = len1 + len2 + len3 + 1;
    full_path = malloc(sizeof(char) * (*len));
    if (full_path == NULL)
        return NULL;
    memset(full_path, '\0', *len);
    memcpy(full_path, first, len1);
    memcpy(full_path + len1, second, len2);
    memcpy(full_path + len1 + len2, third, len3);
    full_path[len1 + len2 + len3] = '\0';
    return full_path;
}

static char *
pid_to_str(pid_t pid)
{
    char *str = malloc(sizeof(char) * pid);

    memset(str, '\0', pid);
    sprintf(str, "%d", pid);
    return str;
}

static char *
get_proc_maps_path(pid_t child_pid)
{
    const char *path = "/proc/";
    char *pid_str = pid_to_str(child_pid);
    const char *file_name = "/maps";
    char *full_path = NULL;
    size_t len = 0;

    //printf("Pid _%u_ -> _%s_\n", child_pid, pid_str); //
    if (pid_str == NULL)
        return NULL;
    full_path = concat_3_string(path, pid_str, file_name, &len);
    free(pid_str);
    if (full_path == NULL) {
        perror("Malloc");
        return NULL;
    };
    return full_path;
}

static FILE *
get_maps_fd(pid_t child_pid)
{
    char *full_path = NULL;
    FILE *fd = NULL;

    if (child_pid != 0)
        full_path = get_proc_maps_path(child_pid);
    else
        full_path = "/proc/self/maps";
    if (full_path == NULL)
        return NULL;
    // printf("Opening maps file _%s_\n", full_path); //
    fd = fopen(full_path, "r");
    if (fd == NULL)
        fprintf(stderr, "Cannot open %s for mapping.\n", full_path);
    if (child_pid != 0)
        free(full_path);
    return fd;
}

static void
check_and_add_to_handler(mygeneric_linked_list_handler_t *handler,
    proc_maps_int_t *map)
{
    size_t len = 0;
    Elf64_Ehdr *header = (Elf64_Ehdr *) my_mapfile(map->file_name, &len);

    if (!(map->rights & READ_ACCESS)) {
        proc_maps_int_destroy(map);
        return;
    }
    if (!(map->rights & EXEC_ACCESS)) {
        proc_maps_int_destroy(map);
        return;
    }
    if (header->e_type != ET_DYN) {
        munmap(header, len);
        proc_maps_int_destroy(map);
        return;
    }
    mygeneric_linked_list_handler_add_node(handler, map, handler->element, 0);
    munmap((void *) header, len);
}

static void
parse_file_content(mygeneric_linked_list_handler_t *handler, FILE *fd)
{
    char *line = NULL;
    size_t len = 0;
    proc_maps_int_t *current = NULL;
    int max_line = 500;

    for (int i = 0; i < max_line; i++) {
        if (getline(&line, &len, fd) <= 0)
            break;
        // printf("Parsing line _%s_\n", line); ///
        current = proc_maps_int_init(line);
        if (line != NULL) {
            free(line);
            line = NULL;
        }
        if (current == NULL)
            continue;
        check_and_add_to_handler(handler, current);
    }
    // printf("Parsing over.\n");
    return;
}

//  @brief  Return a handler of proc_maps_int_t struct
mygeneric_linked_list_handler_t *
get_maps_list(pid_t child_pid)
{
    mygeneric_linked_list_handler_t *handler =
        mygeneric_linked_list_handler_init();
    FILE *fd = NULL;

    if (handler == NULL)
        return NULL;
    fd = get_maps_fd(child_pid);
    if (fd == NULL) {
        mygeneric_linked_list_handler_destroy(handler, true, false);
        return NULL;
    }
    parse_file_content(handler, fd);
    fclose(fd);
    return handler;
}
