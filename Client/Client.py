import socket
import json

PORT = 8826
IP = "127.0.0.1"


def build_message(code, payload_dict):
    # 1. Serialize dictionary to JSON string
    payload_json = json.dumps(payload_dict)

    # 2. Encode JSON string to bytes (utf-8)
    payload_bytes = payload_json.encode('utf-8')

    # 3. Calculate length and convert it to 4 little-endian bytes
    length_bytes = len(payload_bytes).to_bytes(4, byteorder='little')

    # 4. Return final packet
    return bytes([code]) + length_bytes + payload_bytes


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.connect((IP, PORT))
        msg = sock.recv(1024).decode()

        data = {
            "username": "Alice",
            "password": "12345"
        }

        message = build_message(1, data)
        sock.sendall(message)

        msg = sock.recv(1024).decode()

        print(msg)


if __name__ == "__main__":
    main()
