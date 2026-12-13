#How to run the Server in Ubuntu:
1. Open Terminal from the project directory
2. Compile Server solution:
```bash
g++ -std=c++17 -Wall -Wextra \
    Server_TCP.cpp TcpServer.cpp ClientConnection.cpp \
    Discussion.cpp RequestHandler.cpp Post.cpp \
    -o server
```
3. Run
```bash
./server
```

# Unit Tests

Tests are located in the `tests` folder.

**Compile:**
```bash
g++ tests/test_client_connection.cpp ClientConnection.cpp -o test_network
```

**Run:**
```bash
./test_network
```

Each test shows `PASS` or `FAIL` with an error message if available. All tests run even if one fails.