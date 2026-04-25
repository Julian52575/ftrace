/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** proc / pid / maps -> proc_maps_t
*/
#include "../../includes/maps.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

proc_maps_int_t *
proc_maps_convert_to_int(proc_maps_t *map)
{
    proc_maps_int_t *int_map = malloc(sizeof(proc_maps_int_t));

    if (int_map == NULL)
        return NULL;
    memset(int_map, '\0', sizeof(proc_maps_int_t));
    int_map->file_name = strdup(map->file_name);
    int_map->start_address = strtoll(map->start_address, NULL, 16);
    int_map->end_address = strtoll(map->end_address, NULL, 16);
    int_map->offset = strtoll(map->offset, NULL, 16);
    int_map->device1 = atoll(map->device1);
    int_map->device2 = atoll(map->device2);
    int_map->inode = atoll(map->inode);
    if (map->rights[0] == 'r')
        int_map->rights += READ_ACCESS;
    if (map->rights[1] == 'w')
        int_map->rights += WRITE_ACCESS;
    if (map->rights[2] == 'x')
        int_map->rights += EXEC_ACCESS;
    if (map->rights[3] == 'p')
        int_map->rights += P_ACCESS;
    return int_map;
}

proc_maps_t *
proc_maps_init(const char *file_line)
{
    size_t len = strlen(file_line);
    char *dup = NULL;
    proc_maps_t *map = NULL;

    if (len <= 50)
        return NULL;
    dup = strdup(file_line);
    if (dup == NULL)
        return NULL;
    dup[len - 1] = '\0';
    map = (proc_maps_t *) dup;
    map->padding1 = '\0';
    map->padding2 = '\0';
    map->padding3 = '\0';
    map->padding4 = '\0';
    map->padding5 = '\0';
    map->padding6 = '\0';
    memset(map->padding7, '\0', 19);
    if (map->file_name[0] == '[') {
        free(map);
        return NULL;
    }
    return map;
}

// 631fc09cf000-631fc09d3000 r-xp 00002000 103:04 5898388 19x' ' /usr/bin/cat
proc_maps_int_t *
proc_maps_int_init(const char *file_line)
{
    proc_maps_t *map = proc_maps_init(file_line);
    proc_maps_int_t *map_int = NULL;

    if (map == NULL)
        return NULL;
    map_int = proc_maps_convert_to_int(map);
    free(map);
    return map_int;
}

void
proc_maps_int_destroy(proc_maps_int_t *maps)
{
    free(maps->file_name);
    free(maps);
}
