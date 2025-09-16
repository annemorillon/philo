NAME			= philo

# Flags
FLAGS			= -Wall -Wextra -Werror -g2
C_FLAGS			= $(FLAGS)

# Includes
INCLUDES_FLAG	= -I$(INCLUDES_DIR)
INCLUDES_DIR	= INCLUDES
INCLUDES		= philo.h 

# Sources
SRC_PATH		= src/
SRCS			= main.c \
				parsing.c \
				utils.c \
				execution.c
SOURCES			= $(addprefix $(SRC_PATH), $(SRC))

# Objects
OBJ				= $(SRCS:.c=.o)
OBJECTS			= $(addprefix $(OBJ_DIR), $(OBJ))
OBJ_DIR			= obj/

# Libft
LIBFT_DIR		= libft/
LIBFT			= $(LIBFT_DIR)libft.a
LIBFT_FLAGS		= -L$(LIBFT_DIR) -lft
INCLUDES_FLAG	+= -I$(LIBFT_DIR)

all: $(LIBFT) $(NAME)

$(NAME): $(OBJECTS)
	cc $(C_FLAGS) $(OBJECTS) $(LIBFT_FLAGS) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_PATH)%.c | $(OBJ_DIR)
	cc $(C_FLAGS) $(INCLUDES_FLAG) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR) all --no-print-directory

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

clean:
	rm -rf obj
	rm -rf obj_bonus

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean --no-print-directory

re: fclean all

.PHONY :all clean flean re