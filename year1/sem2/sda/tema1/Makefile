CFLAGS=-std=c99

build: tema1

tema1: tema1.o memory.o move.o other.o
	gcc tema1.o memory.o move.o other.o -o tema1 -lm -Wall

tema1.o: tema1.c
	gcc $(CFLAGS) -c tema1.c

memory.o: memory.c
	gcc $(CFLAGS) -c memory.c

move.o: move.c
	gcc $(CFLAGS) -c move.c

other.o: other.c
	gcc $(CFLAGS) -c other.c

run: build
	./tema1

clean:
	rm *.o tema1
