/*
** EPITECH PROJECT, 2024
** ftrace
** File description:
** toto
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void
tutu(void)
{
    char msg[] = "I am in tutu\n";
    size_t len = strlen(msg);

    write(1, msg, len);
}

void
toto(void)
{
    char msg[] = "I am in toto\n";
    size_t len = strlen(msg);

    write(1, msg, len);
}

int main(void)
{
    char msg[] = "I am in toto's main\n";
    size_t len = strlen(msg);

    write(1, msg, len);
    toto();
    tutu();
    return 0;
}
