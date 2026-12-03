# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/20 17:44:17 by alegaspa          #+#    #+#              #
#    Updated: 2026/12/03 14:54:43 by vduryee          ###   ########.fr        #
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
		  	insert_sort.c\
		  	butterfly_sort.c\
			butterfly_utils.c\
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

-include $(DEPFILE) $(BONUS_DEPFILE)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@echo "Tkt ça process $< → $@"
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): FORCE
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

%.o: %.c $(HEAD) $(BONUS_HEAD)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BONUS_NAME): $(CHECKER_OBJS) $(LIBFT)
	@echo "This is where the fun begins..."
	@$(CC) $(CFLAGS) $(CHECKER_OBJS) $(LIBFT) -o $(BONUS_NAME)

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@rm -f $(OBJS) $(BONUS_OBJS) $(DEPFILE) $(BONUS_DEPFILE)
	@echo "Le bordel .o et .d  est nettoyé patron O7 !"

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@rm -f $(NAME) $(BONUS_NAME)
	@echo "Wallah c'est tout propre chef !"

re: fclean all
	@echo "Tié un tigre RAWR !"

bonus: $(BONUS_NAME)

FORCE:

.PHONY: all clean fclean re FORCE bonus
