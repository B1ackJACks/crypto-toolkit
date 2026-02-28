CC = gcc
CFLAGS = -std=c11 -Iinclude
TARGET = crypto
SRCS = src/main.c src/caesar.c src/affine.c src/column.c src/enigma.c src/viegener.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean