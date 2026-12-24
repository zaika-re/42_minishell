CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g
NAME		= minishell
RM			= rm -rf

SRCS		= main.c \
			0_utils/utils.c \
			0_utils/utils2.c \
			1_lexer/ft_identify_token.c \
			1_lexer/ft_lexer_utils.c \
			1_lexer/ft_lexer.c \
			2_expander/ft_expander.c \
			2_expander/ft_append.c \
			2_expander/ft_cleanup_quotes.c \
			2_expander/ft_expander_helper.c \
			3_parser/ft_parser.c \
			3_parser/ft_parser_helper.c \
			3_parser/ft_handle_heredoc.c \
			4_executer/signals.c \
			4_executer/zfunction_help.c \
			4_executer/wait.c \
			4_executer/5_builtins/env.c \
			4_executer/5_builtins/exit.c \
			4_executer/5_builtins/echo.c \
			4_executer/5_builtins/export.c \
			4_executer/5_builtins/export_utils.c \
			4_executer/5_builtins/cd.c \
			4_executer/5_builtins/unset.c \
			4_executer/5_builtins/pwd.c \
			4_executer/exec_builtins.c \
			4_executer/exec_simple.c \
			4_executer/path.c \
			4_executer/loop_pipe.c \
			4_executer/ft_copy_env.c \
			4_executer/redirections.c \
			6_free/ft_free_all_memory.c \
			6_free/ft_free_utils.c
OBJS		= $(SRCS:.c=.o)
INC			= -I includes

LIBFT_PATH	= ./libft
LIBFT		= $(LIBFT_PATH)/libft.a
LIBS		= -L $(LIBFT_PATH) -lft

#PRINTF_PATH = ./printf
#PRINTF		= $(PRINTF_PATH)/libftprintf.a

VAL 		= valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes

RESET		= \033[0m
GREEN		= \033[32;01m
BLUE		= \033[34;01m
RED			= \033[31;01m
YELLOW		= \033[0;93m
CYAN		= \033[0;96m

.PHONY: 	all clean fclean re logo

all: 		logo $(NAME)

$(LIBFT): 	./libft/*.c
			@echo "$(BLUE)----Compiling lib----$(RESET)"
			@$(MAKE) -C $(LIBFT_PATH) > /dev/null 2>&1
			@echo "$(GREEN)libft ready!$(RESET)"

#$(PRINTF):	./printf/*.c
			@echo "$(BLUE)----Compiling lib----$(RESET)"
			@$(MAKE) -C $(LIBFT_PATH) > /dev/null 2>&1
			@echo "$(GREEN)printf ready!$(RESET)"

$(NAME): 	$(OBJS) $(LIBFT)
			@$(CC) $(CFLAGS) $(OBJS) $(INC) -o $(NAME) $(LIBS) -lreadline
			@echo "\033[33mMinishell Compiled! \033[31mᕦ(♥\033[32m_\033[31m♥\033[32m)ᕤ"

%.o: 		%.c
			@$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
			@$(RM) $(OBJS) > /dev/null 2>&1
			@$(MAKE) clean -C $(LIBFT_PATH) > /dev/null 2>&1
			@echo "$(CYAN)Cleaned all .o files.$(RESET)"

fclean: 	clean
			@$(RM) $(NAME) $(LIBFT)
			@echo "$(CYAN)Cleaned $(NAME) and libft.$(RESET)"

re:			fclean all

logo:
			@echo "																						   "
			@echo "${ROSE}   ███╗   ███╗██╗███╗   ██╗██╗███████╗██╗  ██╗███████╗██╗     ██╗        ${RESET}"
			@echo "${ROSE}   ████╗ ████║██║████╗  ██║██║██╔════╝██║  ██║██╔════╝██║     ██║        ${RESET}"
			@echo "${ROSE}   ██╔████╔██║██║██╔██╗ ██║██║███████╗███████║█████╗  ██║     ██║        ${RESET}"
			@echo "${ROSE}   ██║╚██╔╝██║██║██║╚██╗██║██║╚════██║██╔══██║██╔══╝  ██║     ██║        ${RESET}"
			@echo "${ROSE}   ██║ ╚═╝ ██║██║██║ ╚████║██║███████║██║  ██║███████╗███████╗███████╗   ${RESET}"
			@echo "${ROSE}   ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝   ${RESET}"