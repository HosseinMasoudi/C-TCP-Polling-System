# C TCP Polling System

A simple client-server voting application written in C using TCP sockets and POSIX threads.

## Overview

This project contains a polling server and a terminal client. The server listens on a port, sends poll options to each connected client, receives a vote, updates the vote count, and prints the live result in the server terminal.

The current poll options are:

- Arsenal
- PSG

## Features

- TCP socket communication between client and server
- Multi-client support using POSIX threads
- Thread-safe vote counting with a mutex
- Simple terminal-based client interface
- Live vote results printed by the server
- Basic invalid vote handling

## Project Structure

```text
.
├── server.c   # Polling server code
├── client.c   # Voting client code
└── README.md  # Project documentation
```

## Requirements

- GCC
- Linux or another POSIX-compatible system
- pthread support

## Build

Compile the server:

```bash
gcc -Wall -Wextra -pthread server.c -o server
```

Compile the client:

```bash
gcc -Wall -Wextra client.c -o client
```

## Run

Start the server with a port number:

```bash
./server 5555
```

In another terminal, run the client with the same port:

```bash
./client 5555
```

The client will show the poll options:

```text
Welcome to the Polling Server!
Poll Options:
1. Arsenal
2. PSG
Enter your choice:
```

Enter `1` or `2` to vote.

## Example Server Output

After a client votes, the server prints the current result:

```text
Ready To Get Votes on port 5555...
Current Votes:
Arsenal: 1
PSG: 0
```

## How It Works

1. The server creates a TCP socket and listens for clients.
2. Each client connection is handled in a separate thread.
3. The server sends the available poll options to the client.
4. The client sends the selected option number.
5. The server validates the vote and updates the vote count.
6. A mutex protects the shared vote data from race conditions.
7. The server prints the updated vote count.

## Notes

- The client connects to `127.0.0.1`, so the server and client are expected to run on the same machine by default.
- The server runs forever until it is stopped manually with `Ctrl+C`.
- Poll options are currently hardcoded in `server.c`.

## License

This project is free to use for learning and educational purposes.
