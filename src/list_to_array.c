/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** list_to_array.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../my.h"

int size_list(env_list_t *list)
{
    int count = 0;

    while (list) {
        count++;
        list = list->next;
    }
    return count;
}

void free_env_array(char **enva)
{
    for (int i = 0; enva[i]; i++)
        free(enva[i]);
    free(enva);
}

char *fill_case(char *line, env_list_t *list, char **enva)
{
    int len = my_strlen(list->key) + my_strlen(list->info) + 2;

    line = malloc(len);
    if (!line) {
        free_env_array(enva);
        return NULL;
    }
    line = my_strcpy(line, list->key);
    line = my_strcat(line, "=");
    line = my_strcat(line, list->info);
    return line;
}

char **list_to_env(env_list_t *list)
{
    int size = size_list(list);
    char **enva = malloc((size + 1) * sizeof(char *));

    if (!enva)
        return NULL;
    for (int i = 0; list; i++) {
        enva[i] = fill_case(enva[i], list, enva);
        list = list->next;
    }
    enva[size] = NULL;
    return enva;
}
