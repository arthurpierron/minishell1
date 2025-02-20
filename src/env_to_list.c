/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** env_to_list.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../my.h"

char *separ_line(char *env_line)
{
    char **tab_line = NULL;
    int is_in = 0;

    for (int i = 0; env_line[i] != '\0'; i++)
        if (env_line[i] == '=')
            is_in = 1;
    if (is_in)
        tab_line = my_str_to_word_array(env_line, "=");
    if (!tab_line)
        return NULL;
    return tab_line[1];
}

char *take_key(char *env_line, int len_key)
{
    char *key = malloc(sizeof(char) * (len_key + 1));

    if (!key)
        return NULL;
    my_strncpy(key, env_line, len_key);
    key[len_key] = '\0';
    return key;
}

env_list_t *create_node(char *env_line)
{
    env_list_t *new = malloc(sizeof(env_list_t));
    char *res = separ_line(env_line);
    int len_key = 0;

    if (!new)
        return NULL;
    if (!res) {
        free(new);
        return NULL;
    }
    for (; env_line[len_key] != '='; len_key++);
    new->key = take_key(env_line, len_key);
    new->info = my_strdup(res);
    new->next = NULL;
    return new;
}

env_list_t *env_to_list(char **env)
{
    env_list_t *head = NULL;
    env_list_t *tail = NULL;
    env_list_t *new = NULL;

    for (int i = 0; env[i]; i++) {
        new = create_node(env[i]);
        if (!new)
            continue;
        if (!head)
            head = new;
        else
            tail->next = new;
        tail = new;
    }
    return head;
}

void free_list(env_list_t *list)
{
    env_list_t *tmp = NULL;

    while (list) {
        tmp = list;
        list = list->next;
        free(tmp->key);
        free(tmp->info);
        free(tmp);
    }
}
