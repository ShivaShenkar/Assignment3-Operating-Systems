CC = clang++
CFLAGS = -g -Wall -Wextra
LDFLAGS = -g -pg

OBJ = main.o pointsCollection.o

main: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^
	# after execution run 'gprof ./main gmon.out > analysis.txt'


%.o: %.cpp
	$(CC) $(CFLAGS) -c $<

all:main
clean:
	rm -rf main *.o analysis.txt gmon.out