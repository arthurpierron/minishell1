/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** exec_in_shell.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../my.h"

char *cat_exec_cmd(char *cmd, char *path_i)
{
    int len = my_strlen(cmd) + my_strlen(path_i) + 2;
    char *path_exec = malloc(sizeof(char) * len);

    strcpy(path_exec, path_i);
    strcat(path_exec, "/");
    strcat(path_exec, cmd);
    return path_exec;
}

void handle_exit_env(char **parse_cmd, char **path, char **env)
{
    if (my_strcmp(parse_cmd[0], "exit") == 0) {
        free_tab(parse_cmd);
        free_tab(path);
        exit(0);
    }
    if (my_strcmp(parse_cmd[0], "env") == 0)
        for (int i = 0; env[i] != NULL; i++)
            write(1, env[i], my_strlen(env[i]));
}

char *find_executable(char *cmd, char **path)
{
    char *path_exec = NULL;

    for (int i = 0; path[i] != NULL; i++) {
        path_exec = cat_exec_cmd(cmd, path[i]);
        if (access(path_exec, X_OK) == 0)
            return path_exec;
    }
    return NULL;
}

void execute_fork(char *path_exec, char **parse_cmd, char **env)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == 0) {
        execve(path_exec, parse_cmd, env);
        perror("execve");
        exit(84);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        perror("fork");
    }
}

void execute_command(char *cmd, char **path, char **env)
{
    char **parse_cmd = my_str_to_word_array(cmd, " ");
    char *path_exec = NULL;

    if (!parse_cmd[0]) {
        write(1, "arg ", 4);
        return;
    }
    handle_exit_env(parse_cmd, path, env);
    path_exec = find_executable(parse_cmd[0], path);
    if (!path_exec) {
        free(path_exec);
        path_exec = parse_cmd[0];
    }
    if (path_exec)
        execute_fork(path_exec, parse_cmd, env);
}
