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
#include <signal.h>
#include "../my.h"

char *cat_exec_cmd(char *cmd, char *path_i)
{
    int len = my_strlen(cmd) + my_strlen(path_i) + 2;
    char *path_exec = malloc(sizeof(char) * len);

    my_strcpy(path_exec, path_i);
    my_strcat(path_exec, "/");
    my_strcat(path_exec, cmd);
    return path_exec;
}

void print_env_list(env_list_t *envl)
{
    while (envl) {
        write(1, envl->key, my_strlen(envl->key));
        write(1, "=", 1);
        write(1, envl->info, my_strlen(envl->info));
        write(1, "\n", 1);
        envl = envl->next;
    }
}

static int builtins(char **parse_cmd, env_list_t *envl,
    char **path, char **enva)
{
    if (my_strcmp(parse_cmd[0], "exit") == 0) {
        free_list(envl);
        free_tab(parse_cmd);
        free_tab(path);
        free_tab(enva);
        exit(0);
    }
    if (my_strcmp(parse_cmd[0], "env") == 0) {
        print_env_list(envl);
        return 0;
    }
    return 1;
}

static int handle_builtins(char **parse_cmd, char **path,
    env_list_t *envl, char **enva)
{
    if (builtins(parse_cmd, envl, path, enva) == 0)
        return 0;
    if (my_strcmp(parse_cmd[0], "cd") == 0) {
        my_cd(parse_cmd);
        return 0;
    }
    if (my_strcmp(parse_cmd[0], "setenv") == 0) {
        my_setenv(&envl, parse_cmd[1], parse_cmd[2]);
        return 0;
    }
    if (my_strcmp(parse_cmd[0], "unsetenv") == 0) {
        my_unsetenv(&envl, parse_cmd[1]);
        return 0;
    }
    return 1;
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

static void handle_execve_error(char *cmd)
{
    write(1, cmd, my_strlen(cmd));
    write(1, ": Command not found.\n", 21);
    exit(84);
}

static void handle_child_signal(int status)
{
    char *signal_msg = NULL;

    if (WIFSIGNALED(status)) {
        signal_msg = strsignal(WTERMSIG(status));
        if (signal_msg) {
            write(2, signal_msg, my_strlen(signal_msg));
            write(2, " (core dumped)\n", 15);
        }
    }
}

void execute_fork(char *path_exec, char **parse_cmd, char **env)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == 0) {
        execve(path_exec, parse_cmd, env);
        handle_execve_error(parse_cmd[0]);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
        handle_child_signal(status);
    } else {
        write(2, "fork: error\n", 12);
    }
}

void execute_command(char *cmd, char **path, env_list_t *envl)
{
    char **parse_cmd = my_str_to_word_array(cmd, " \t");
    char *path_exec = NULL;
    char **enva = NULL;

    if (!parse_cmd[0])
        return;
    enva = list_to_env(envl);
    if (!handle_builtins(parse_cmd, path, envl, enva)) {
        free_tab(parse_cmd);
        return;
    }
    free_tab(enva);
    enva = list_to_env(envl);
    path_exec = find_executable(parse_cmd[0], path);
    if (!path_exec) {
        free(path_exec);
        path_exec = parse_cmd[0];
    }
    if (path_exec)
        execute_fork(path_exec, parse_cmd, enva);
}
