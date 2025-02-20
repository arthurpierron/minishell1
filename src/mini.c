/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** mini.c
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include "../my.h"

void display_name(void)
{
    write(1, "$> ", 3);
}

char *read_command(void)
{
    char *buffer = NULL;
    size_t len = 0;
    ssize_t nread = getline(&buffer, &len, stdin);

    if (nread == -1) {
        free(buffer);
        return NULL;
    }
    buffer[nread - 1] = '\0';
    return buffer;
}

char **get_in_env(char **env, char *search)
{
    char *path = NULL;
    char **parse_path = NULL;

    for (int i = 0; env[i] != NULL; i++)
        if (my_strncmp(env[i], search, my_strlen(search)) == 0) {
            path = env[i] + my_strlen(search);
            break;
        }
    parse_path = my_str_to_word_array(path, ":");
    if (!parse_path)
        return NULL;
    return parse_path;
}

void free_tab(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        free(tab[i]);
    free(tab);
}

static void sig_handler(int signo)
{
    if (signo == SIGINT) {
        write(1, "\n$> ", 4);
    }
}

static void setup_signal(void)
{
    signal(SIGINT, sig_handler);
}

int main(int ac, char **av, char **env)
{
    char *cmd = NULL;
    char **path = NULL;
    env_list_t *envl = env_to_list(env);

    (void)ac;
    (void)av;
    setup_signal();
    path = get_in_env(env, "PATH=");
    while (1) {
        display_name();
        cmd = read_command();
        if (cmd == NULL)
            break;
        execute_command(cmd, path, envl);
        free(cmd);
    }
    return 0;
}
