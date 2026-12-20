TARGET = mini_shell
OBJ = mini_shell.c input_parser.c builtin_cmds.c helper_func.c executor.c
CC = gcc

all:
	$(CC) -o $(TARGET) $(OBJ)

clean:
	rm -rf *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all