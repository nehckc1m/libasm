#include <stdio.h>
#include <string.h>

size_t  ft_strlen(const char *s);
char    *ft_strcpy(char *dest, const char *src);
int     ft_strcmp(const char *s1, const char *s2);

int main(void)
{
    // ft_strlen
    printf("strlen hello : %zu\n", ft_strlen("hello"));
    printf("strlen vrai  : %zu\n", strlen("hello"));

    // ft_strcpy
    char buf[20];
    ft_strcpy(buf, "world");
    printf("strcpy : %s\n", buf);

    // ft_strcmp
    printf("strcmp aa/ab : %d\n", ft_strcmp("aa", "ab"));
    printf("strcmp vrai  : %d\n", strcmp("aa", "ab"));
    printf("strcmp ab/ab : %d\n", ft_strcmp("ab", "ab"));
}