CC=gcc
CFLAGS=-Wall -Wextra -Iinclude -g
SRC=$(wildcard src/*.c)
OBJ=$(SRC:.c=.o)
BIN=Albentia

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJ) $(BIN) report.txt
