CC = clang++
CFLAGS = -g -Wall -Wextra
MAINSRC = main.cpp
PCSRC = pointsCollection.cpp
OBJ = main.o pointsCollection.o

main: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^


%.o: %.cpp
	$(CC) $(CFLAGS) -c $<

all: main
clean:
	rm -rf main *.o