# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/20 17:44:17 by alegaspa          #+#    #+#              #
#    Updated: 2026/12/07 09:50:17 by alegaspa         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g -MP -MMD -I$(LIBFT_DIR)

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= main.c\
			ft_init.c\
			ft_init_utils.c\
		  	ft_init_more_utils.c\
		  	ft_normalize.c\
		  	selector.c\
		  	ops.c\
		  	combined_ops.c\
		  	selection_sort.c\
		  	butterfly_sort.c\
			butterfly_utils.c\
			merge_sort.c\
			adaptive_sort.c\
			bench_helper.c\
			ft_printf.c\
			ft_printf_err_utils.c\
			ft_printf_utils.c

BONUS_SRCS	= bonus_checker.c\
			bonus_checker_utils.c\
			bonus_ops.c\
			bonus_combined_ops.c\
			
HEAD		= structs.h\
			helpers.h\
			ops.h\
			algo_sort.h\
			butterfly_utils.h\
			ft_printf.h\
			ft_printf_err.h

BONUS_HEAD	= bonus.h

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS 	= $(BONUS_SRCS:.c=.o)
CHECKER_OBJS	= $(filter-out main.o ops.o combined_ops.o,$(OBJS)) $(BONUS_OBJS)

DEPFILE		= $(OBJS:.o=.d)
BONUS_DEPFILE = $(BONUS_OBJS:.o=.d)

all: 
	@$(MAKE) --no-print-directory -q $(NAME); \
	status=$$?; \
	if [ $$status -eq 1 ]; then \
		echo "Building $(NAME)..."; \
		$(MAKE) --no-print-directory $(NAME); \
	elif [ $$status -eq 0 ]; then \
		echo "$(NAME) already compiled."; \
	else \
		exit $$status; \
	fi

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@echo $(NAME) compiled !
	@$(MAKE) --no-print-directory banner

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

%.o: %.c $(HEAD) $(BONUS_HEAD)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BONUS_NAME): $(CHECKER_OBJS) $(LIBFT)
	@echo "This is where the fun begins..."
	@$(CC) $(CFLAGS) $(CHECKER_OBJS) $(LIBFT) -o $(BONUS_NAME)

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@rm -f $(OBJS) $(BONUS_OBJS) $(DEPFILE) $(BONUS_DEPFILE)
	@echo "Removed objects and depfiles."

fclean:
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@rm -f $(OBJS) $(BONUS_OBJS) $(DEPFILE) $(BONUS_DEPFILE)
	@rm -f $(NAME) $(BONUS_NAME)
	@echo "Everything has successfully been removed."

re:
	@echo "Recompiling $(NAME)..."
	@$(MAKE) --no-print-directory fclean
	@$(MAKE) --no-print-directory all

bonus: $(BONUS_NAME)

banner:
	@printf '\033[1;93m%s\033[0m\n' \
		'		 ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀'\
⠀⠀⠀⠀⠀⠀	        '   		    ⠀   ⠀⣀⠀⠀⠀⢀⣾⣿⡄   ⣀	'\
		'		 ⢶⣦⣄⡀⠀⠀⠀⣼⡏⠀⠀⡠⠾⠿⠿⠿⢄⠀⠀⢹⣷⡀⠀⠀⢀⣠⣤⡶'\
		'		 ⠘⣿⣿⣿⣿⣶⣼⣿⠁⠀⣠⣷⡀⠀⠀⠀⣼⣆⠀⠈⣿⣷⣶⣾⣿⣿⣿⠃'\
		'		 ⠀⠈⠛⣛⣛⣻⣿⣿⠀⣰⣿⣿⣷⡀⢀⣼⣿⣿⣦⠀⣿⣿⣟⣛⣛⠛⠁'\
		'		 ⢿⣿⣿⣿⣿⣿⣿⣿⣧⡀⠀⠀⠀⢠⡄⠀⠀⠀⢀⣰⣿⣿⣿⣿⣿⣿⣿⡿'\
		'		 ⠘⠿⠟⠛⣩⣴⣿⣿⣿⣿⡆⠀⠀⣼⣷⡀⠀⢰⣿⣿⣿⣿⣶⣍⡙⠻⠿⠃'\
⠀		'		  ⠀⢰⣿⣿⡿⠋⣼⣿⡿⠁⠀⣼⣿⣿⣷⠀⠈⢻⣿⣷⠙⢿⣿⣿⡆'\
		' 		⠀⠀ ⠀⠙⠋⠀⣼⣿⣿⠃⠀⠘⠿⣿⣿⠿⠃⠀⠘⣿⣿⣧⠀⠙⠋'\
		'		 ⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⠟⠁⢀⣸⣇⡀⠈⠻⣦⡀'\
 		'		 ⠀⠀⠀⠀⠀⠀⠀⣤⣤⣥⣄⠀⢸⣿⣿⡇⠀⣠⣬⣤⣤'\
		'		 ⠀⠀⠀⠀⠀⠀⠀⠻⠄⠀⠉⠀⠈⣿⣿⠁⠀⠉⠀⠠⠟'\
		'	 ⠀⠀⠀⠀⠀⠀⠀	⠀⠀⠀⠀⠀⠀⢘⡃'

.PHONY: all clean fclean re bonus

		'	         /\'\
		'	        /  \'\
		'	       /    \'\
		'	      /______\'\
		'	     /\      /\'\
		'	    /  \    /  \'\
		'	   /    \  /    \'\
		'	  /______\/______\'\
