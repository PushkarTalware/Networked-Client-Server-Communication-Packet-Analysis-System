CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

all: bin/server bin/client

bin/server: src/server.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/server.cpp -o bin/server

bin/client: src/client.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/client.cpp -o bin/client

clean:
	rm -rf bin
