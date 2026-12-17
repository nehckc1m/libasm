NAME    = libasm.a

SRCS    = ft_strlen.s \
          ft_strcpy.s \
          ft_strcmp.s \
          ft_write.s \
          ft_read.s \
		  ft_strdup.s \
		  ft_calloc.s

OBJS    = $(SRCS:.s=.o)

NASM    = nasm
NFLAGS  = -f elf64
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.s
	$(NASM) $(NFLAGS) $< -o $@

test: $(NAME)
	$(CC) $(CFLAGS) tst.c -L. -lasm -o test 
	rm -f $(OBJS)
	./test

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) test

re: fclean all

.PHONY: all clean fclean re test