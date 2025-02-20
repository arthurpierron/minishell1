/*
** EPITECH PROJECT, 2024
** copy str
** File description:
** copy str
*/
#include <stdlib.h>

char *my_strcpy(char *dest, char const *src)
{
    int i = 0;

    if (!src)
        return NULL;
    for (; src[i] != '\0'; i++)
        dest[i] = src[i];
    dest[i] = '\0';
    return dest;
}
