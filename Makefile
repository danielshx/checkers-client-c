CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = sysprak-client
SRC = $(wildcard *.c)
OBJS = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

.PHONY: all clean