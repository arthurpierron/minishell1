/*
** EPITECH PROJECT, 2024
** strdup
** File description:
** task01
*/
#include <stdlib.h>
#include "../my.h"

char *my_strdup(char const *src)
{
    char *str = NULL;
    int i = 0;

    if (!src)
        return NULL;
    str = malloc(sizeof(char) * my_strlen(src) + 1);
    if (!str)
        return NULL;
    for (; src[i] != '\0'; i++)
        str[i] = src[i];
    str[i] = '\0';
    return str;
}
