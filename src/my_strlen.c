/*
** EPITECH PROJECT, 2024
** my_strlen
** File description:
** len
*/

int my_strlen(char const *str)
{
    int i = 0;

    if (!str)
        return 0;
    for (; str[i] != '\0'; i++);
    return i;
}
