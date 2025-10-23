NAME = server
CLIENT = client
BONUS_SERVER = server_bonus
BONUS_CLIENT = client_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS_SERVER = server.c utils.c
SRCS_CLIENT = client.c utils.c
SRCS_BONUS_SERVER = server_bonus.c utils_bonus.c
SRCS_BONUS_CLIENT = client_bonus.c utils_bonus.c

OBJS_SERVER = $(SRCS_SERVER:.c=.o)
OBJS_CLIENT = $(SRCS_CLIENT:.c=.o)
OBJS_BONUS_SERVER = $(SRCS_BONUS_SERVER:.c=.o)
OBJS_BONUS_CLIENT = $(SRCS_BONUS_CLIENT:.c=.o)

all: $(NAME) $(CLIENT)

bonus: $(BONUS_SERVER) $(BONUS_CLIENT)

$(NAME): $(OBJS_SERVER)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS_SERVER)

$(CLIENT): $(OBJS_CLIENT)
	$(CC) $(CFLAGS) -o $(CLIENT) $(OBJS_CLIENT)

$(BONUS_SERVER): $(OBJS_BONUS_SERVER)
	$(CC) $(CFLAGS) -o $(BONUS_SERVER) $(OBJS_BONUS_SERVER)

$(BONUS_CLIENT): $(OBJS_BONUS_CLIENT)
	$(CC) $(CFLAGS) -o $(BONUS_CLIENT) $(OBJS_BONUS_CLIENT)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS_SERVER) $(OBJS_CLIENT) $(OBJS_BONUS_SERVER) $(OBJS_BONUS_CLIENT)

fclean: clean
	rm -f $(NAME) $(CLIENT) $(BONUS_SERVER) $(BONUS_CLIENT)

re: fclean all

.PHONY: all bonus clean fclean re