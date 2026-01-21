CC = g++
CFLAGS = -g
EXNAME = client

SRCNAMES = client.cpp utils.cpp json.hpp

.PHONY: build

build: $(EXNAME)

$(EXNAME): $(SRCNAMES)
	$(CC) $(CFLAGS) $(SRCNAMES) -o $(EXNAME)

run:
	./$(EXNAME)

clean:
	rm -f $(EXNAME)
