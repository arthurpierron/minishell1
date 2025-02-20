/*
** EPITECH PROJECT, 2024
** strncmp
** File description:
** task07
*/

int my_strncmp(char const *s1, char const *s2, int n)
{
    int i = 0;

    for (; s1[i] != '\0' && s2[i] != '\n'; i++)
        if (i < n && s1[i] != s2[i])
            return s1[i] - s2[i];
    if (i < n)
        return s1[i] - s2[i];
    return 0;
}
