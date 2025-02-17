/*
** EPITECH PROJECT, 2024
** strcat
** File description:
** strcat
*/

char *my_strcat(char *dest, char const *src)
{
    int l = 0;
    int i = 0;

    for (; dest[l] != '\0'; l++);
    for (; src[i] != '\0'; i++)
        dest[i + l] = src[i];
    dest[i + l] = '\0';
    return dest;
}
