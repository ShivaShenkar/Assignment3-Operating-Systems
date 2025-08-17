CC = clang++
CFLAGS = -g -Wall -Wextra
SERSRC = server.cpp pointsCollection.cpp
CLSRC = client.cpp

all: server client

server: $(SERSRC)
	$(CC) $(CFLAGS) -o $@ $^

client: $(CLSRC)
	$(CC) $(CFLAGS) -o $@ $^


.PHONY: clean

clean:
	rm -rf server client *.o