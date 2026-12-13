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

## Request Processing Unit Tests

Tests are located in `tests/test_request_handler.cpp`.

**Compile:**

```bash
g++ -std=c++17 -Wall -Wextra -I. \
tests/test_request_handler.cpp \
RequestHandler.cpp Discussion.cpp Post.cpp \
-o test_processing
```

**Run:**

```bash
./test_processing
```

The tests cover single and multiple posts, GET_ALL,
optional fields, invalid requests, invalid collections,
timestamp formatting, ID restoration and multiline descriptions.

Each test displays PASS or FAIL, followed by a summary
of the total tests passed.



## Advanced Feature - ADV2

The server supports filtering discussion posts by author
or topic using the GET_FILTERED command.

Example request:

{"command":"GET_FILTERED","field":"author","value":"Alice"}

Filtering uses exact, case-sensitive matching.
All matching posts are returned in one logical response.
If no posts match, an empty posts array is returned.

Five additional unit tests cover:
- Filtering by author
- Filtering by topic
- No matching posts
- Invalid filter requests
- Case-sensitive matching

The request processing test suite now contains 14 tests.
