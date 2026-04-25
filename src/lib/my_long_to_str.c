/*
** EPITECH PROJECT, 2022
** my_int_to_str
** File description:
** int → str
*/
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static size_t
my_get_long_lenght(long nb)
{
    size_t i = 0;

    if (nb == 0)
        return 1;
    if (nb < 0)
        return 1 + my_get_long_lenght(nb * -1);
    for (; (nb / pow(10, i)) > 0; i++);
    return i;
}

static char *
my_long_to_str_neg(long nb, char *str)
{
    size_t lenght = my_get_long_lenght(nb);

    str[0] = '-';
    str[lenght + 1] = '\0';
    nb *= -1;
    for (size_t i = 0; nb > 10; i++) {
        str[lenght--] = (nb % 10) + 48;
        nb /= 10;
    }
    str[1] = nb + 48;
    return str;
}

static char *
my_long_to_str_pos(long nb, char *str)
{
    size_t lenght = my_get_long_lenght(nb);

    str[lenght] = '\0';
    --lenght;
    while (nb > 9) {
        str[lenght--] = (nb % 10) + 48;
        nb /= 10;
    }
    str[0] = nb + 48;
    return str;
}

char *
my_long_to_str(long nb, char *str)
{
    size_t nb_length = my_get_long_lenght(nb);

    if (str == NULL) {
        str = malloc(sizeof(char) * (nb_length + 1));
        memset(str, '\0', nb_length + 1);
    }
    if (nb == 0) {
        str[0] = '0';
        str[1] = '\0';
        return str;
    }
    if (nb < 0)
        return my_long_to_str_neg(nb, str);
    return my_long_to_str_pos(nb, str);
}
