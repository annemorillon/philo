NAME			= philo

# Flags
FLAGS			= -Wall -Wextra -Werror -g3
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
				thread.c \
				execution.c \
				exec_utils.c
SOURCES			= $(addprefix $(SRC_PATH), $(SRC))

# Objects
OBJ				= $(SRCS:.c=.o)
OBJECTS			= $(addprefix $(OBJ_DIR), $(OBJ))
OBJ_DIR			= obj/

all: $(NAME)

$(NAME): $(OBJECTS)
	cc $(C_FLAGS) $(OBJECTS) -o $(NAME)
# 	@echo "\033[33;32m✔ Compilation"

$(OBJ_DIR)%.o: $(SRC_PATH)%.c | $(OBJ_DIR)
	cc $(C_FLAGS) $(INCLUDES_FLAG) -c $< -o $@
	

$(OBJ_DIR):
	mkdir $(OBJ_DIR)

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY :all clean flean re