CC = gcc
CFLAGS = -g -Wall

SRC_FILES = main.c to_sat.c cnf_sat.c list.c
OBJ_FILES = $(patsubst %.c, %.o, $(SRC_FILES))

EXECUTABLE = main

.PHONY: all build run clean

all: build

build: $(EXECUTABLE)

$(EXECUTABLE): $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: build
	./$(EXECUTABLE) $(INPUT) $(OUTPUT)

clean:
	rm -f $(EXECUTABLE) $(OBJ_FILES)
