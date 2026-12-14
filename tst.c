#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

size_t  ft_strlen(const char *s);
char    *ft_strcpy(char *dest, const char *src);
int     ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char    *ft_strdup(const char *s);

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
    printf("read ret : %zd, contenu : [%s]\n", ret, rbuf);
    close(fd);

    // ft_read : fd invalide
    errno = 0;
    ret = ft_read(-1, rbuf, 10);
    printf("read fd -1 : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));
    errno = 0;
    ret = read(-1, rbuf, 10);
    printf("vrai read  : ret=%zd errno=%d (%s)\n", ret, errno, strerror(errno));

    char *d = ft_strdup("hello");
    printf("[%s] %s\n", d, d == NULL ? "NULL!" : "ok");
    free(d);

    d = ft_strdup("");
    printf("vide : [%s]\n", d);
    free(d);

    return 0;
}