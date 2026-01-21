#!/usr/bin/python3
import math
import base64


def xor(a, b):
    return bytes([x ^ y for x, y in zip(a, b)])


class LCG:
    def __init__(self, a, b):
        self.a = a
        self.b = b
        self.mod = 2 ** 16
        self.state = 0

    def next(self):
        self.state = (self.a * self.state + self.b) % self.mod
        return self.state


def generate_key(a, b, length):
    lcg = LCG(a, b)
    states = [lcg.next() for _ in range(math.ceil(length / 2))]
    key = b"".join([state.to_bytes(2, "little") for state in states])
    return key


def brute_force_lcg(ciphertext):
    length = len(ciphertext)
    for a in range(1337, 10001):
        for b in range(1337, 10001):
            key = generate_key(a, b, length)
            plaintext = xor(ciphertext, key)
            if b"SpeishFlag" in plaintext:
                print(plaintext)
                return


if __name__ == '__main__':
    cipertext = base64.b64decode("wnpD/0f1h5fCxdMDye/L+sq/0tDju9L6xK+HoMao0raH7IfsrZnG+sqzyb+HtNL61L+Ht8azh7TGqdO/rYnXv86pz5zLu8Ch853249Dv6J/Ov5G7lezylNKvnunGv56S/p/OsMOA0Yna")
    brute_force_lcg(cipertext)

