CXX = mpic++
CXXFLAGS = -pthread -Wall -g
SRC = tema2.cpp peer.cpp tracker.cpp utils/data.cpp utils/utils.cpp
TARGET = tema2

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@

build: all

clean:
	rm -f $(TARGET)

.PHONY: all clean
