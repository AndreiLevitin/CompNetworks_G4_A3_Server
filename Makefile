CXX = g++
FLAGS = -std=c++17 -Wall -Wextra -I.
SOURCES = main.cpp TcpServer.cpp ClientConnection.cpp PostStorage.cpp Discussion.cpp RequestHandler.cpp Post.cpp

all: server

server: $(SOURCES) $(wildcard *.h)
	$(CXX) $(FLAGS) $(SOURCES) -o server

test_network: tests/test_client_connection.cpp ClientConnection.cpp ClientConnection.h
	$(CXX) $(FLAGS) tests/test_client_connection.cpp ClientConnection.cpp -o test_network

test_processing: tests/test_request_handler.cpp RequestHandler.cpp Discussion.cpp Post.cpp
	$(CXX) $(FLAGS) tests/test_request_handler.cpp RequestHandler.cpp Discussion.cpp Post.cpp -o test_processing

test: test_network test_processing
	./test_network
	./test_processing

run: server
	./server

clean:
	rm -f server test_network test_processing

.PHONY: all test run clean
