# Before compiling the server

Install the required tools and libraries on Ubuntu:
```bash
sudo apt update
sudo apt install build-essential nlohmann-json3-dev
```

build-essential — includes the G++ compiler and Make.
nlohmann-json3-dev — JSON library for C++.

# How to run the Server in Ubuntu

1. Open Terminal from the project directory.
2. Compile the server:

   ```bash
   make
   ```

3. Run:

   ```bash
   ./server
   ```

## How to stop the Server in Ubuntu

To stop the server, press Ctrl+C in the terminal. Posts are saved to `posts.json` when the server stops normally.

## Unit Tests

Tests are located in the `tests` folder.

Compile:

```bash
make test_network
```

Run:

```bash
./test_network
```

Each test shows `PASS` or `FAIL` with an error message if available. All tests run even if one fails.

## Request Processing Unit Tests

Tests are located in `tests/test_request_handler.cpp`.

Compile:

```bash
make test_processing
```

Run:

```bash
./test_processing
```

The tests cover single and multiple posts, GET_ALL, optional fields, invalid requests, invalid collections, timestamp formatting, ID restoration and multiline descriptions.
Each test displays PASS or FAIL, followed by a summary of the total tests passed.

To compile and run both test suites:

```bash
make test
```

## Advanced Feature - ADV2

The server supports filtering discussion posts by author or topic using the GET_FILTERED command.

Example request:

```json
{"command":"GET_FILTERED","field":"author","value":"Alice"}
```

Filtering uses exact, case-sensitive matching. All matching posts are returned in one logical response. If no posts match, an empty posts array is returned.

Five additional unit tests cover:
- Filtering by author
- Filtering by topic
- No matching posts
- Invalid filter requests
- Case-sensitive matching

The request processing test suite now contains 14 tests.

## Response size limit

The maximum TCP message size is 1,048,576 bytes (1 MiB). If a server response exceeds this limit, the server returns a short JSON error response instead.