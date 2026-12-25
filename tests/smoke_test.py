"""Integration test of the original TCP lending protocol (local use only)."""
import socket
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def command(stream, request, expected):
    stream.write((request + "\n").encode())
    stream.flush()
    response = stream.readline().decode().strip()
    assert response.startswith(expected), (request, response)
    return response


def main():
    with socket.socket() as listener:
        listener.bind(("127.0.0.1", 0))
        port = listener.getsockname()[1]
    server = subprocess.Popen(
        [str(ROOT / "build" / "server"), str(port)],
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
    )
    try:
        for _ in range(30):
            try:
                first = socket.create_connection(("127.0.0.1", port), timeout=1)
                break
            except OSError:
                if server.poll() is not None:
                    raise RuntimeError("Server terminated early")
                time.sleep(0.1)
        else:
            raise RuntimeError("Server did not start")
        with first, socket.create_connection(("127.0.0.1", port), timeout=3) as second:
            first.settimeout(3)
            second.settimeout(3)
            with first.makefile("rwb") as a, second.makefile("rwb") as b:
                command(a, "LIST", "ERR STATE not_authenticated")
                command(a, "HELLO alice", "OK HELLO")
                command(b, "HELLO bob", "OK HELLO")
                command(a, "LIST", "OK LIST")
                command(a, "BORROW 1", "OK BORROWED")
                command(b, "BORROW 1", "ERR")
                command(a, "RETURN 1", "OK RETURNED")
                command(b, "BORROW 1", "OK BORROWED")
                command(b, "RETURN 1", "OK RETURNED")
                command(a, "QUIT", "OK BYE")
                command(b, "QUIT", "OK BYE")
        print("PASS: two clients, authentication state, inventory and borrowing conflict")
    finally:
        server.terminate()
        try:
            server.wait(timeout=5)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait()


if __name__ == "__main__":
    main()
