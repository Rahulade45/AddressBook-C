CC = gcc
CFLAGS = -Wall -Werror -g -Iinclude
SRC = src/main.c src/operations.c src/file_handler.c src/validation.c
OBJ = $(SRC:.c=.o)
TARGET = address_book

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)