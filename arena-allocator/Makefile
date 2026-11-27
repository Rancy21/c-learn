
CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -g

TARGET = arena
SRC = arena_allocator.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean

