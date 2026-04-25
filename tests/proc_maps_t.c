/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** unit test for proc maps
*/
#include "../includes/maps.h"
#include <stddef.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>

static void
test_int_struct(proc_maps_t *map)
{
    proc_maps_int_t *i_map = proc_maps_convert_to_int(map);

    assert(i_map != NULL);
    proc_maps_int_dump(i_map); //
    assert(strcmp(i_map->file_name, "/usr/bin/cat") == 0);
    assert(i_map->start_address == 0x6178e416b000);
    assert(i_map->end_address == 0x6178e416f000);
    assert(i_map->offset == 0x2000);
    assert(i_map->device1 == 103);
    assert(i_map->device2 == 4);
    assert(i_map->inode == 5898388);
    assert(i_map->rights & READ_ACCESS);
    assert(i_map->rights & EXEC_ACCESS);
    assert(i_map->rights & P_ACCESS);
    assert(!(i_map->rights & WRITE_ACCESS));
    free(i_map->file_name);
    free(i_map);
}

int main(void)
{
    const char line[] = "6178e416b000-6178e416f000 r-xp 00002000 103:04 5898388                   /usr/bin/cat\n\0";
    proc_maps_t *current = proc_maps_init(line);

    assert(current != NULL);
    printf("%s", line); //
    assert(current->file_name[0] != '\t');
    assert(current->file_name[1] != '\t');
    proc_maps_dump(current); //
    assert(strcmp(current->file_name, "/usr/bin/cat") == 0);
    test_int_struct(current);
    free(current);
    return 0;
}
