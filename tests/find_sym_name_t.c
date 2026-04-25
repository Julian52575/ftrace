/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** unit tests for find_symbol_name_by_addr of whatever I named it
*/
#include "../includes/ftrace.h"
#include "../includes/lib.h"
#include <assert.h>

int main(void)
{
    size_t len = 0;
    void *file_start = my_openfile("tests/my_objdump.out", &len);
    const char *name = NULL;

    assert(file_start != NULL);
    name = find_symbol_name_from_addr64(file_start, 0x1289);
    assert(name != NULL);
    assert(strcmp(name, "main") == 0);
    name = find_symbol_name_from_addr64(file_start, 0x654654654);
    assert(name == NULL);
    return 0;
}
