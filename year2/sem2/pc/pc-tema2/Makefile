CC = g++
CCFLAGS = -g

.PHONY: build clean

build: server subscriber

run-server:
	./server 12345
run-subscriber:
	./subscriber id1 127.0.0.1 12345

server: server.cpp utils.cpp
	$(CC) -o $@ $^ $(CCFLAGS)
subscriber: subscriber.cpp utils.cpp
	$(CC) -o $@ $^ $(CCFLAGS)

clean:
	rm -f server subscriber
