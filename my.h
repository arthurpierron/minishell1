/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** header file task02
*/
#include <stdarg.h>

#ifndef MY_H
    #define MY_H

char **my_str_to_word_array(char const *str, char *separ);
int my_strncmp(char const *s1, char const *s2, int n);
char *my_strcat(char *dest, char const *src);
int my_strlen(char const *str);
int my_strcmp(char const *s1, char const *s2);
void free_tab(char **tab);
void execute_command(char *cmd, char **path, char **env);
char *my_strcpy(char *dest, char const *src);
void my_cd(char **args);

#endif /* MY_H */
