CFLAGS = -Wall -Werror -Wextra
DEBUG_CFLAGS = -g3 -fsanitize=address
TARGET = my_readline

SRC = my_readline.c main.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

debug: CFLAGS += $(DEBUG_CFLAGS)
debug: re

clean:
	rm -f *.o

fclean: clean
	rm -f $(TARGET)

re: fclean all
