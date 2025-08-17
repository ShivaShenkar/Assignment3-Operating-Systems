CC = clang++
CFLAGS = -g -Wall -Wextra


all: server client

server: server.cpp pointsCollection.cpp
	$(CC) $(CFLAGS) -o $@ $^

client: client.cpp
	$(CC) $(CFLAGS) -o $@ $^


clean:
	rm -rf server client *.o