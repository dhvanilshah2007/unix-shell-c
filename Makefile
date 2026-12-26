TARGET = mini_shell
OBJ = main.c input_parser.c builtin_cmds.c helper_func.c executor.c pipelines.c signals.c
CC = gcc
CFLAGS = -Wall -Wextra -Werror

all:
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

clean:
	rm -rf *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all