NAME		= get_next_line.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -D BUFFER_SIZE=5

# Liste de tes fichiers sources
SRCS		= get_next_line.c get_next_line_utils.c

# Transformation des .c en .o
OBJS		= $(SRCS:.c=.o)

# Règle principale
all:		$(NAME)

# Création de la bibliothèque statique (.a)
$(NAME):	$(OBJS)
			ar rcs $(NAME) $(OBJS)

# Compilation des objets (.c -> .o)
# L'option -D BUFFER_SIZE permet de définir la taille si tu fais "make re"
.c.o:
			$(CC) $(CFLAGS) -I. -c $< -o $@

# Nettoyage des fichiers objets
clean:
			rm -f $(OBJS)

# Nettoyage complet (objets + nom du programme)
fclean:		clean
			rm -f $(NAME)

# Recompilation complète
re:			fclean all

.PHONY:		all clean fclean re
