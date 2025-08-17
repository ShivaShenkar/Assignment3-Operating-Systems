CC = clang++
CFLAGS = -g -Wall -Wextra
SEROBJ = server.o pointsCollection.o
CLOBJ = client.o

all: server client

server: $(SEROBJ)
	$(CC) $(CFLAGS) -o $@ $^

client: $(CLOBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.cpp
	$(CC) $(CFLAGS) -c $<

clean:
	rm -rf server client *.o