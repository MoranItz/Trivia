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


def create_signup():
    user = input("Enter username: ")
    password = input("Enter password: ")

    data = {
        "username": f"{user}",
        "password": f"{password}"
    }

    return data


def create_login():
    user = input("Enter username: ")
    password = input("Enter password: ")
    email = input("Enter email: ")

    data = {
        "username": f"{user}",
        "password": f"{password}",
        "email": f"{email}"
    }

    return data


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.connect((IP, PORT))

        msg = sock.recv(1024).decode()
        print(msg)

        message = ""
        code = 0

        while code != "3":
            code = int(input("Choose option: \n1 - Log in \n2 - Sign up \n3 - Exit\n - "))

            if code == 1:
                data = create_signup()
            elif code == 2:
                data = create_login()

            if code != 3:
                message = build_message(code, data)
            else:
                message = "".encode()

            sock.sendall(message)

            msg = sock.recv(1024).decode()

            print(msg + "\n")


if __name__ == "__main__":
    main()
