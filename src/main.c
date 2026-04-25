/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** main
*/
#include "../includes/ftrace.h"
#include <stdbool.h>
#include <stdio.h>

int main(int ac, char *const *av, char **env)
{
    ftracer_t *ftracer = NULL;

    if (ac < 2) {
        printf("%s", usage);
        return 84;
    }
    if (strcmp(av[1], "--help") == 0
    || strcmp(av[1], "-h") == 0) {
        printf("%s", usage);
        return 0;
    }
    ftracer = ftracer_init(ac, av, env);
    if (ftracer == NULL)
        return 84;
    return my_ftrace(ftracer);
}
