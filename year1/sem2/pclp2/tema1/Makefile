CC = gcc
CFLAGS = -Wall -g

build: main

main: main.o operations.o other.o functions.o
	$(CC) -o main $^ 

main.o: main.c
	$(CC) $(CFLAGS) -c $^

operations.o: operations.c
	$(CC) $(CFLAGS) -c $^

other.o: other.c
	$(CC) $(CFLAGS) -c $^

functions.o: functions.c
	$(CC) $(CFLAGS) -c $^

run: build
	./main

clean:
	rm -f *.o main
	