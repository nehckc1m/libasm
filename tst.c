#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

size_t  ft_strlen(const char *s);
char    *ft_strcpy(char *dest, const char *src);
int     ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char    *ft_strdup(const char *s);
void    *ft_calloc(size_t count, size_t size);



void		ft_check_strdup(void)
{
	char	dup[] = "New Malloc";
	char	dup1[] = "little";
	char	dup2[] = "Very big malloc, libasm is a project that was very interesting to me at the time and I am doing a test of my function with a rather large sentence without any goal, but here I fill as I can thank you for ignoring this sentence, there even punctuation or spelling, this is a crash test !";
	printf("============================================\n");
	printf("================ Ft_strdup =================\n");
	printf("============================================\n\n");
	printf("\033[36mresultat : libasm\033[00m\n");
	printf("return : |%s|\n", ft_strdup(dup));
	printf("\033[36mresultat : libc\033[00m\n");
	printf("return : |%s|\n\n", strdup(dup));
	printf("\033[36mresultat : libasm\033[00m\n");
	printf("return : |%s|\n", ft_strdup(dup1));
	printf("\033[36mresultat : libc\033[00m\n");
	printf("return : |%s|\n\n", strdup(dup1));
	printf("\033[36mresultat : libasm\033[00m\n");
	printf("return : |%s|\n", ft_strdup(dup2));
	printf("\033[36mresultat : libc\033[00m\n");
	printf("return : |%s|\n\n", strdup(dup2));
}


int main(void)
{
    // ft_strlen
    printf("strlen hello : %zu\n", ft_strlen("helloooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo"));
    printf("vrai strlen  : %zu\n", strlen("helloooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo"));
    printf("strlen vide : %zu\n", ft_strlen(""));
    printf("vrai strlen  : %zu\n", strlen(""));
    printf("----\n");

    // ft_strcpy
    char buf[999];
    char *r = ft_strcpy(buf, "worldddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddd");
    printf("%s %s\n", buf, r == buf ? "ok" : "KO");   // world ok
    ft_strcpy(buf, "");
    printf("[%s]\n", buf);                              // []
    printf("----\n");

    // ft_strcmp
    printf("strcmp aa/ab : %d\n", ft_strcmp("aa", "ab"));
    printf("vrai strcmp  : %d\n", strcmp("aa", "ab"));
    printf("strcmp ab/ab : %d\n", ft_strcmp("ab", "ab"));
    printf("vrai strcmp  : %d\n", strcmp("ab", "ab"));

    printf("----\n");


    // ft_write : cas normal
    ssize_t ret = ft_write(1, "hello\n", 6);
    printf("write ret : %zd (attendu 6)\n", ret);

    // ft_write : fd invalide
    errno = 0;
    ret = ft_write(-1, "a", 1);
    printf("write fd -1 : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));
    errno = 0;
    ret = write(-1, "a", 1);
    printf("vrai write  : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));
    printf("----\n");
    // ft_read : lecture d'un fichier
    char rbuf[64];
    int fd = open("tst.c", O_RDONLY);
    printf("open fd = %d\n", fd);
    if (fd < 0)
    {
        perror("open");
        return 1;
    }
    ret = ft_read(fd, rbuf, 20);
    rbuf[ret > 0 ? ret : 0] = '\0';
    printf("read ret  : %zd, contenu : [%s]\n", ret, rbuf);
    ret = read(fd, rbuf, 20);
    rbuf[ret > 0 ? ret : 0] = '\0';
    printf("vrai read : %zd, contenu : [%s]\n", ret, rbuf);
    close(fd);

    // ft_read : fd invalide
    errno = 0;
    ret = ft_read(-1, rbuf, 10);
    printf("read fd -1 : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));
    errno = 0;
    ret = read(-1, rbuf, 10);
    printf("vrai read  : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));
    printf("----\n");

    char *d = ft_strdup("hello worldddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddddd");
    printf("[%s] %s\n", d, d == NULL ? "NULL!" : "ok");
    free(d);

    d = ft_strdup("");
    printf("vide : [%s]\n", d);
    free(d);
    printf("----\n");
    // cas normal : tout doit être à 0
    unsigned char *p = ft_calloc(10, 4);
    int ok = 1;
    for (int i = 0; i < 40; i++)
        if (p[i] != 0) ok = 0;
    printf("calloc 10x4 : %s\n", ok ? "OK, tout à 0" : "KO");
    free(p);

    // overflow : NULL + ENOMEM, comme le vrai calloc
    volatile size_t big = SIZE_MAX;

    errno = 0;
    void *q = ft_calloc(big, 2);
    printf("overflow : %p errno=%d (%s)\n", q, errno, strerror(errno));
    errno = 0;
    q = calloc(big, 2);
    printf("vrai     : %p errno=%d (%s)\n", q, errno, strerror(errno));

    // taille 0 : pas de crash
    void *z = ft_calloc(0, 5);
    printf("calloc 0 : %p\n", z);
    free(z);
    return 0;
}