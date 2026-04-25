/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** dump proc map struct
*/
#include "../../includes/maps.h"
#include <stdio.h>

static void
check_print_right(uint8_t right, uint8_t check, char succ_char)
{
    if (right & check)
        printf("%c", succ_char);
    else
        printf("-");
}

static void
dump_int_right(proc_maps_int_t *maps)
{
    printf("\tAccess rights ");
    check_print_right(maps->rights, READ_ACCESS, 'r');
    check_print_right(maps->rights, WRITE_ACCESS, 'w');
    check_print_right(maps->rights, EXEC_ACCESS, 'x');
    check_print_right(maps->rights, P_ACCESS, 'p');
    printf("\n");
}

void
proc_maps_int_dump(proc_maps_int_t *maps)
{
    printf("Dumping:\t %s (int) map.\n", maps->file_name);
    printf("\tStart address:\t 0x%0lx.\n", maps->start_address);
    printf("\tEnd address:\t 0x%0lx.\n", maps->end_address);
    dump_int_right(maps);
    printf("\tOffset:\t 0x%0lx.\n", maps->offset);
    printf("\tDevice:\t %lu:%lu.\n", maps->device1, maps->device2);
    printf("\tInode:\t %lu.\n", maps->inode);
    printf("End of dump...\n");
}

void
proc_maps_dump(proc_maps_t *maps)
{
    printf("Dumping:\t %s map.\n", maps->file_name);
    printf("\tStart address:\t %s.\n", maps->start_address);
    printf("\tEnd address:\t %s.\n", maps->end_address);
    printf("\tAccess rights:\t %s.\n", maps->rights);
    printf("\tOffset:\t %s.\n", maps->offset);
    printf("\tDevice:\t %s:%s.\n", maps->device1, maps->device2);
    printf("\tInode:\t %s.\n", maps->inode);
    printf("End of dump...\n");
}
