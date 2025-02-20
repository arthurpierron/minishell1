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
char *my_strcpy(char *dest, char const *src);
void my_cd(char **args);
typedef struct env_list {
    char *key;
    char *info;
    struct env_list *next;
} env_list_t;
void execute_command(char *cmd, char **path, env_list_t *envl);
env_list_t *env_to_list(char **env);
char *my_strdup(char const *src);
char *my_strncpy(char *dest, char const *src, int n);
char **list_to_env(env_list_t *list);
void free_list(env_list_t *list);
void my_setenv(env_list_t **envl, char *key, char *value);
void my_unsetenv(env_list_t **envl, char *key);

#endif /* MY_H */
