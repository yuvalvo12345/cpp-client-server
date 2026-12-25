# Multithreaded Inventory Lending Server

A C++17 client-server application for managing a shared lending inventory over TCP, developed as a collaborative Computer Science course project at SCE.

## Features

- TCP client and server using POSIX sockets.
- Thread-per-client handling of independent connections.
- Shared inventory with mutex-protected operations and condition-variable waiting.
- Line-based command protocol, input validation and explicit error responses.
- Item borrowing, returning, listing and waiting for availability.

## Architecture

```mermaid
flowchart LR
    A[Client A] -->|TCP| S[Server]
    B[Client B] -->|TCP| S
    S --> T1[Client thread]
    S --> T2[Client thread]
    T1 --> M[Inventory manager]
    T2 --> M
    M --> I[Shared items]
```

## Build and run on Linux

Requires GNU Make and a C++17 compiler with POSIX sockets and pthread support.

```sh
make
./build/server 5050
```

In another terminal:

```sh
./build/client 127.0.0.1 5050
```

| Command | Purpose |
|---|---|
| `HELLO alice` | Establish a username |
| `LIST` | List inventory |
| `BORROW 1` | Borrow an item |
| `RETURN 1` | Return an item |
| `WAIT 1` | Wait for item availability |
| `QUIT` | Close the connection |

This is a learning project, not an internet-facing production service. The original protocol does not implement password authentication, encryption or robust abuse controls. Run on a trusted, isolated environment.

## Source layout

- `src/server.cpp` – connection handling and command protocol.
- `src/client.cpp` – interactive TCP client.
- `src/InventoryManager.*` – shared inventory and synchronization.
- `src/Item.*` – item state and operations.

Original collaborative coursework by Yuval Volevich and a course partner. Student IDs and partner personal identifiers have been removed. Source logic is preserved; build tooling and documentation were added for the portfolio. Published as a collaborative coursework portfolio with permission confirmed by the contributor.

## Verification

The server and client were compiled with GCC using the included Makefile. A local loopback smoke test confirmed HELLO, LIST, BORROW, RETURN and QUIT against the server. Compiler warnings remain in the original source (exception caught by value and member initialization order); concurrent WAIT behavior has not been exhaustively tested.

Run the reproducible integration test with:

```sh
make test
```

The test checks two simultaneous client connections, unauthenticated command rejection, exclusive borrowing, return, and a second successful borrow. GitHub Actions is configured to run the same test on pushes and pull requests.
