NAME 		= libft.a

FLAGS 		= -Wall -Wextra -Werror -march=native

# Includes
INCLUDES_FLAG 	= -I$(INCLUDES_DIR)
INCLUDES_DIR 	= INCLUDES
INCLUDES		= includes/libf.h \
				includes/get_next_line.h

#Sources Libft
SRC_PATH		= src/
SRCS			= ft_atoi.c \
				ft_bzero.c \
				ft_calloc.c \
				ft_itoa.c \
				ft_isalnum.c \
				ft_isalpha.c \
				ft_isascii.c \
				ft_isdigit.c \
				ft_isprint.c \
				ft_memchr.c \
				ft_memcmp.c \
				ft_memcpy.c \
				ft_memmove.c \
				ft_memset.c \
				ft_putchar_fd.c \
				ft_putendl_fd.c \
				ft_putnbr_fd.c \
				ft_putstr_fd.c \
				ft_split.c \
				ft_strchr.c \
				ft_strdup.c \
				ft_striteri.c \
				ft_strjoin.c \
				ft_strlcat.c \
				ft_strlcpy.c \
				ft_strlen.c \
				ft_strmapi.c \
				ft_strncmp.c \
				ft_strnstr.c \
				ft_strrchr.c \
				ft_strtrim.c \
				ft_substr.c \
				ft_tolower.c \
				ft_toupper.c \
				ft_lstsize.c \
				ft_lstnew.c \
				ft_lstadd_front.c \
				ft_lstlast.c \
				ft_lstadd_back.c \
				ft_lstclear.c \
				ft_lstdelone.c \
				ft_lstiter.c \
				ft_lstmap.c \
				get_next_line.c \
				get_next_line_utils.c
SOURCES			= $(addprefix $(SRC_PATH), $(SRC))

# Objects
OBJ 			= $(SRCS:.c=.o)
OBJECTS			= $(addprefix $(OBJ_DIR), $(OBJ))
OBJ_DIR			= obj/

all: $(NAME)

$(NAME): $(OBJECTS)
	ar rcs $(NAME) $(OBJECTS)

$(OBJ_DIR)%.o: $(SRC_PATH)%.c | $(OBJ_DIR)
	cc $(C_FLAGS) $(INCLUDES_FLAG) -c $< -o $@

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY :all clean flean re bonus