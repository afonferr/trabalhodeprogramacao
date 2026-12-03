CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic
LDFLAGS = -lm
TARGET = programa
SRCS = main.c dados.c ficheiros.c estatistica.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean