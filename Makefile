NAME    = libftprintf.a

CC  = cc 
CFLAGS  = -Wall -Wextra -Werror
AR  = ar rcs
RM  = rm -f
SOURCES = ft_printf.c ft_printstr.c ft_printhex.c ft_printnbr.c ft_printptr.c ft_printuns.c
OBJECTS = $(SOURCES:.c=.o)


all: $(NAME)

# Lien de l'exécutable
$(NAME): $(OBJECTS)
	$(AR)	$(NAME)	$(OBJECTS)

# Compilation des fichiers .c en .o avec génération des dépendances
%.o: %.c ft_printf.h
	$(CC)	$(CFLAGS)	-c	$<	-o	$@

# Nettoyage
clean:
	$(RM)	$(OBJECTS)

fclean: clean
	$(RM)	$(NAME)

re: fclean all
