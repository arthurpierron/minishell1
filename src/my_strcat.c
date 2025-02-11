/*
** EPITECH PROJECT, 2024
** strcat
** File description:
** strcat
*/

char *my_strcat(char *dest, char const *src)
{
    int l = 0;

    for (int i = 0; dest[i] != '\0'; i++)
        l += 1;
    for (int i = 0; src[i] != '\0'; i++)
        dest[i + l] = src[i];
    return dest;
}
