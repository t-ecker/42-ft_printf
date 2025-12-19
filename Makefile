NAME = libftprintf.a

CC = cc
CFLAGS = -Wall -Werror -Wextra

LIBFT_DIR = ./libft
LIBFT = $(LIBFT_DIR)/libft.a

SRC = 	./src/ft_printf.c \
		./src/parse.c \
		./src/print_c.c \
		./src/print_d.c \
		./src/print_p.c \
		./src/print_s.c \
		./src/print_u.c \
		./src/print_x.c


OBJ_DIR = ./obj
OBJ_FILES		=	$(patsubst ./src/%.c, $(OBJ_DIR)/%.o, $(SRC))


all: $(NAME)

$(NAME): $(LIBFT) $(OBJ_FILES)
	@ar rcs $(NAME) $(OBJ_FILES) $(LIBFT)

$(LIBFT):
	@$(MAKE) extra -C $(LIBFT_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: ./src/%.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re