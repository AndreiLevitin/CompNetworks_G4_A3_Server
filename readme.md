#How to run the Server in Ubuntu:
1. Open Terminal from the project directory
2. Compile Server solution:
g++ -std=c++17 -Wall -Wextra \
    Server_TCP.cpp ClientConnection.cpp \
    Discussion.cpp RequestHandler.cpp Post.cpp \
    -o server

3. Run
./server