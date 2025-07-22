NAME :=	pipex

LIBFT_DIR := ./libft
LIBFT := $(LIBFT_DIR)/libft.a

LIBS := $(LIBFT)

DEPS :=	$(LIBFT_DIR)/libft.h \
		pipex_utils.h

SRCS :=	main.c \
		parse_cmds.c \
		parent_utils.c \
		execute_command.c \
		read_infile.c \
		clean_up.c

OBJS_DIR :=	./objs
OBJS :=	$(SRCS:%.c=$(OBJS_DIR)/%.o)

CC = cc
CWARN = -Wall -Wextra -Werror
CINCLUDES = -I. -I$(LIBFT_DIR)
CFLAGS = $(CWARN) $(CINCLUDES)
CLIBS = -L$(LIBFT_DIR) -lft

all: $(NAME)

$(NAME): $(OBJS) $(DEPS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(CLIBS) -o $(NAME)

bonus: all

$(OBJS) $(filter %_bonus.o,$(BONUS_OBJS)): $(OBJS_DIR)/%.o: %.c $(DEPS) | $(OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)

$(LIBFT):
	-git subtree pull --prefix=libft libft main
	$(MAKE) -C $(LIBFT_DIR)

libft: $(LIBFT)

clean:
	rm -f $(OBJS)
	rm -df $(OBJS_DIR)
	$(MAKE) -C $(LIBFT_DIR) fclean

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re libft bonus
