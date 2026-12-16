CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -Wextra -g

.PHONY: all clean

all: writer

writer: writer.o
	$(CC) -o writer writer.o

writer.o: writer.c
	$(CC) $(CFLAGS) -c writer.c -o writer.o

clean:
	rm -f writer *.o
