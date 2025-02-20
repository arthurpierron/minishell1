/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** env_function.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../my.h"

void update_env_variable(env_list_t *current, char *value)
{
    free(current->info);
    if (value)
        current->info = my_strdup(value);
    else
        current->info = my_strdup("");
}

env_list_t *create_env_node(char *key, char *value)
{
    env_list_t *new_node = malloc(sizeof(env_list_t));

    if (!new_node)
        return NULL;
    new_node->key = my_strdup(key);
    if (value)
        new_node->info = my_strdup(value);
    else
        new_node->info = my_strdup("");
    new_node->next = NULL;
    return new_node;
}

env_list_t *find_last_node(env_list_t *envl, char *key)
{
    while (envl) {
        if (my_strcmp(envl->key, key) == 0)
            return envl;
        if (!envl->next)
            break;
        envl = envl->next;
    }
    return envl;
}

void my_setenv(env_list_t **envl, char *key, char *value)
{
    env_list_t *last = *envl;
    env_list_t *new_node = NULL;

    if (!envl || !key)
        return;
    last = find_last_node(*envl, key);
    if (my_strcmp(last->key, key) == 0) {
        update_env_variable(last, value);
        return;
    }
    new_node = create_env_node(key, value);
    if (!new_node)
        return;
    if (!*envl)
        *envl = new_node;
    else
        last->next = new_node;
}

static void delete_env_node(env_list_t **envl, env_list_t *previous,
    env_list_t *current)
{
    if (previous)
        previous->next = current->next;
    else
        *envl = current->next;
    free(current->key);
    free(current->info);
    free(current);
}

void my_unsetenv(env_list_t **envl, char *key)
{
    env_list_t *current = *envl;
    env_list_t *previous = NULL;

    while (current) {
        if (my_strcmp(current->key, key) == 0) {
            delete_env_node(envl, previous, current);
            return;
        }
        previous = current;
        current = current->next;
    }
}
