NAME = minishell

# Sources

CC = cc
READLINE_PREFIX := $(shell brew --prefix readline)
CFLAGS += -Wall -Wextra -Werror  -I$(READLINE_PREFIX)/include  -g -fsanitize=address  
LDFLAGS +=  -lreadline -lhistory  -L$(READLINE_PREFIX)/lib -lreadline -lhistory


SRC = 	parsing/parsing.c \
		parsing/clean_memory.c \
		parsing/create_nodes.c \
		parsing/utils.c \
		parsing/tokenize.c \
		parsing/red_node.c \
		parsing/tokens_node.c \
		parsing/cmnd_node.c \
		parsing/environment.c \
		parsing/errors.c \
		parsing/errors1.c \
		parsing/operators.c \
		parsing/utils2.c \
		parsing/expand_variable.c \
		parsing/helper_functions.c \
		parsing/check_syntax_name.c\
		libft/ft_isdigit.c \
		libft/ft_strjoin.c \
		libft/ft_strnstr.c \
		libft/ft_isalnum.c \
		libft/ft_isalpha.c \
		libft/ft_isspace.c \
		libft/ft_split.c \
		libft/ft_strcmp.c \
		libft/ft_strdup.c \
		libft/ft_strlen.c \
		libft/ft_putstr_fd.c \
		libft/ft_substr.c \
		libft/ft_isnumeric.c \
		libft/ft_strlcpy.c \
		libft/ft_strchr.c \
		libft/ft_strncmp.c \
		libft/ft_itoa.c \
		libft/ft_atoi.c \
		execution/builtin_cd.c \
		execution/builtin_echo.c \
		execution/builtin_env.c \
		execution/builtin_exit.c \
		execution/builtin_export.c \
		execution/builtin_pwd.c \
		execution/builtin_unset.c \
		execution/builtin.c \
		execution/exec_external.c \
		execution/execute_cmnds.c \
		execution/fds.c \
		execution/check_path.c \
		execution/redirections.c \
		execution/sig.c \
		execution/utils2.c \
		execution/export_utils.c \
		execution/heredoc.c \
		execution/utils.c \
		main.c \

OBJ = $(SRC:.c=.o)

all: $(NAME)

%.o : %.c minishell.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all 

.PHONY: all clean fclean re