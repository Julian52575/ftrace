/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** unit tests for get_maps_list
*/
#include "../includes/maps.h"
#include <assert.h>
#include <unistd.h>

int main(void)
{
    mygeneric_linked_list_handler_t *handle = get_maps_list(0);
    proc_maps_int_t *current = NULL;

    assert(handle != NULL);
    for (mygeneric_linked_list_t *tmp = handle->head;
    tmp != NULL; tmp = tmp->next) {
        current = tmp->data;
        proc_maps_int_dump(current);
    }
    mygeneric_linked_list_handler_destroy(handle, true, false);
    return 0;
}
