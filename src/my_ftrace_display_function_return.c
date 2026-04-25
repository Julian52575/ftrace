/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** d f l
*/
#include "../includes/ftrace.h"

//simply remove the heading node
static void
remove_last_function_from_hier_archi(ftracer_t *ftracer)
{
    mygeneric_linked_list_handler_remove_node(
        ftracer->function_hierachy_handle,
        ftracer->function_hierachy_handle->element - 1,
        true, false);
}

void
my_ftrace_display_function_return(ftracer_t *ftracer)
{
    mygeneric_linked_list_t *last_function_node =
        ftracer->function_hierachy_handle->head;
    const char *name = NULL;

    if (last_function_node == NULL)
        return;
    name = last_function_node->data;
    if (name == NULL)
        name = "???";
    printf("Leaving function %s\n", name);
    remove_last_function_from_hier_archi(ftracer);
}
