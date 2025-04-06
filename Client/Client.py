import socket

PORT = 8826
IP = "127.0.0.1"


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.connect((IP, PORT))
        msg = sock.recv(1024).decode()
        sock.send("Hello!".encode())
        print(msg)


if __name__ == "__main__":
    main()
