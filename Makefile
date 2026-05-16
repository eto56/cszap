CFLAGS=-std=c11 -g -static 
MAIN=server client
CC=gcc
SRCS=server.c client.c
OBJS=$(SRCS:.c=.o)
TARGET=server client

all: $(TARGET)

server: server.o
	$(CC) $(CFLAGS) -o $@ $^

client: client.o
	$(CC) $(CFLAGS) -o $@ $^

client.o: client.c
	$(CC) $(CFLAGS) -c $<

server.o: server.c
	$(CC) $(CFLAGS) -c $<


# test: main
clean:
		rm -f server client *.o *~ tmp*
        

 