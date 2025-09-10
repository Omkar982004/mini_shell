CC = gcc
CFLAGS = -Wall -g -Iinclude

SRC = src/main.c src/parser.c src/executor.c src/jobs.c
OBJ = $(SRC:.c=.o)
BIN = bin/mini_shell

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

clean:
	rm -f $(OBJ) $(BIN)

