NAME			= philo

# Flags
FLAGS			= -Wall -Wextra -Werror -g2 # -lpthread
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

all: $(NAME)

$(NAME): $(OBJECTS)
	gcc $(C_FLAGS) $(OBJECTS) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_PATH)%.c | $(OBJ_DIR)
	gcc $(C_FLAGS) $(INCLUDES_FLAG) -c $< -o $@

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY :all clean flean re