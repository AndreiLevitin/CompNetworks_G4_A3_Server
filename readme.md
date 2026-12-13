#How to run the Server in Ubuntu:
1. Open Terminal from the project directory
2. Compile Server solution:
```bash
g++ -std=c++17 -Wall -Wextra \
    main.cpp TcpServer.cpp ClientConnection.cpp \
    PostStorage.cpp Discussion.cpp RequestHandler.cpp Post.cpp \
    -o server
```
3. Run
```bash
./server
```

# How to stop the Server in Ubuntu

to stop the Server press ctr+c in the Terminal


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