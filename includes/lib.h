/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** header for lib function
*/
#pragma once
#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

//Open a file
char *
my_openfile(const char *file_path, size_t *len);
//Mmap a file
char *
my_mapfile(const char *file_path, size_t *len);
//Convertion
char *
my_long_to_str(long nb, char *str);
