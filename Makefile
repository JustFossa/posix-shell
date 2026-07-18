CC = gcc
CFLAGS = -Werror -Wextra -Wall -pedantic -std=c11 -D_POSIX_C_SOURCE=200809L -Iinclude -g

SRCS = src/main.c src/parser.c src/executor.c src/signals.c
OBJS = $(SRCS:.c=.o)
TARGET = shell

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean