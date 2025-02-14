/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** handle_cd.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../my.h"

void my_cd(char **args)
{
    char *path = args[1];

    if (!path) {
        write(2, "cd: No argument provided\n", 25);
        return;
    }
    if (chdir(path) == -1)
        write(2, "cd: error\n", 10);
}
