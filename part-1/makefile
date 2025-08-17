CC = clang++
CFLAGS = -g -Wall -Wextra
MAINSRC = main.cpp
PCSRC = pointsCollection.cpp
OBJ = main.o pointsCollection.o

main: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

main.o: $(MAINSRC) pointsCollection.hpp
	$(CC) $(CFLAGS) -c $(MAINSRC)

pointsCollection.o: $(PCSRC) pointsCollection.hpp
	$(CC) $(CFLAGS) -c $(PCSRC)

all: main
clean:
	rm -rf main *.o