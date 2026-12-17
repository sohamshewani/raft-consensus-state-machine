CC=gcc
CFLAGS=-Wall -Werror -g
LDFLAGS=-lm
SRCS=$(wildcard src/*.c)
OBJS=$(SRCS:.c=.o)
TARGET=raft-consensus-state-machine

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(CFLAGS)

%.o: %.c
	$(CC) -c $< $(CFLAGS) -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	make -C tests

clean:
	rm -f $(TARGET) $(OBJS)
	make -C tests clean
