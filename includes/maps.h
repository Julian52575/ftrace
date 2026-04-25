/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** struct for / proc / id / maps
*/
#pragma once
#include "../mygeneric_linked/includes/mygeneric_linked_list.h"
#include <stdint.h>
#include <string.h>
#include <memory.h>
#include <stdlib.h>

//  @brief  Return a handler of proc_maps_int_t struct
mygeneric_linked_list_handler_t *
get_maps_list(pid_t child_pid);

/*
631fc09cf000-631fc09d3000 r-xp 00002000 103:04 5898388
    /usr/bin/cat
71202ba28000-71202bbbd000 r-xp 00028000 103:04 5899229
    /usr/lib/x86_64-linux-gnu/libc.so.6
*/

typedef struct proc_maps_s {
    char start_address[12];
    char padding1;
    char end_address[12];
    char padding2;
    char rights[4];
    char padding3;
    char offset[8];
    char padding4;
    char device1[3];
    char padding5;
    char device2[2];
    char padding6;
    char inode[7];

    //  Only present in some lines
    char padding7[19];
    char file_name[255];
} proc_maps_t;

typedef struct proc_maps_int_s {
    char *file_name;
    intptr_t start_address;
    intptr_t end_address;
    intptr_t offset;
#define READ_ACCESS     0b1000
#define WRITE_ACCESS    0b0100
#define EXEC_ACCESS     0b0010
#define P_ACCESS        0b0001
    uint8_t rights;
    uint64_t device1;
    uint64_t device2;
    uint64_t inode;
} proc_maps_int_t;

proc_maps_t *
proc_maps_init(const char *file_line);
proc_maps_int_t *
proc_maps_int_init(const char *file_line);
void
proc_maps_int_destroy(proc_maps_int_t *maps);

proc_maps_int_t *
proc_maps_convert_to_int(proc_maps_t *map);

void
proc_maps_dump(proc_maps_t *maps);
void
proc_maps_int_dump(proc_maps_int_t *maps);
