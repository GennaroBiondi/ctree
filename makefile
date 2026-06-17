CC = gcc
CFLAGS = -Wall -Wextra -Werror -Isrc -O2

SRC_DIR = src
SRCS := $(shell find src -name "*.c")
OBJS = $(SRCS:.c=.o)

TARGET = ctree

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
