NAME_SERVER = server
NAME_CLIENT = client

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRV_SRC = server.c
CLI_SRC = client.c

all: $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): $(SRV_SRC)
	$(CC) $(CFLAGS) $(SRV_SRC) -o $(NAME_SERVER)

$(NAME_CLIENT): $(CLI_SRC)
	$(CC) $(CFLAGS) $(CLI_SRC) -o $(NAME_CLIENT)

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME_SERVER) $(NAME_CLIENT)

re: fclean all