NAME 		= 	libftprintf.a

CC 			= 	cc
CFLAGS 		=	 -Wall -Werror -Wextra

LIBFT_DIR 	= 	./libft
LIBFT 		= 	$(LIBFT_DIR)/libft.a

SRC 		= 	./src/ft_printf.c \
				./src/parse.c \
				./src/print.c \
				./src/prep_alphabetics.c \
				./src/prep_numerics.c \
				./src/prep_specials.c \

SRC_BONUS 	= 	./src_bonus/ft_printf_bonus.c \
				./src_bonus/parse_bonus.c \
				./src_bonus/print_bonus.c \
				./src_bonus/prep_alphabetics_bonus.c \
				./src_bonus/prep_numerics_bonus.c \
				./src_bonus/prep_specials_bonus.c \

OBJ_DIR		= 	./obj
OBJ_FILES	=	$(patsubst ./src/%.c, $(OBJ_DIR)/%.o, $(SRC))
OBJ_FILES_BONUS	=	$(patsubst ./src_bonus/%.c, $(OBJ_DIR)/%.o, $(SRC_BONUS))

all: .mandatory

.mandatory:	$(LIBFT) $(OBJ_FILES)
	@if [ -f .bonus ]; then rm -f .bonus $(NAME); fi
	cp $(LIBFT) $(NAME)
	ar rcs $(NAME) $(OBJ_FILES)
	touch .mandatory

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: ./src/%.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: ./src_bonus/%.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

bonus: .bonus

.bonus: $(LIBFT) $(OBJ_FILES_BONUS)
	@if [ -f .mandatory ]; then rm -f .mandatory $(NAME); fi
	cp $(LIBFT) $(NAME)
	ar rcs $(NAME) $(OBJ_FILES_BONUS)
	touch .bonus

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) clean -C $(LIBFT_DIR)
	@rm -f .bonus .mandatory

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all

.PHONY: all clean fclean re bonus