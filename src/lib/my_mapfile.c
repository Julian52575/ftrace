/*
** EPITECH PROJECT, 2023
** Tek 1 lib
** File description:
** my_openfile
*/

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/mman.h>

//Open a file and returns the whole buffer
//or NULL if the file cannot be openned
char *
my_mapfile(const char *file_path, size_t *len)
{
    struct stat sb = {0};
    char *buffer = NULL;
    int fd = 0;

    fd = open(file_path, O_RDONLY);
    if (fd == -1)
        return NULL;
    if (stat(file_path, &sb) == -1)
        return NULL;
    if (sb.st_mode == 16893)
        return NULL;
    if (len != NULL)
        *len = sb.st_size;
    buffer = mmap(0, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (buffer == MAP_FAILED)
        buffer = NULL;
    close(fd);
    return buffer;
}
