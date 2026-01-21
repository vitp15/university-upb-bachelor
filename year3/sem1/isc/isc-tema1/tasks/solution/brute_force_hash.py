import crypt
from hmac import compare_digest as compare_hash
import string
import itertools
import threading

target_hash = '$y$j9T$y7iHgvu5ILd2WSvcDlpV0.$tgWHcUb/OlUIXYSEJDibTFfwAdCU0BlBBVu4F6r9K37'

# Generate all combinations of Lower and Digits (Lower+digit+digit)
def generate_combinations(uppercase_letters):
    lowercase = string.ascii_lowercase
    digits = string.digits
    for combination in itertools.product(lowercase, digits, digits):
        for letter in uppercase_letters:
            yield letter + ''.join(combination)

def check_hash(uppercase_letters):
    for candidate in generate_combinations(uppercase_letters):
        hashed = crypt.crypt(candidate, target_hash)
        if compare_hash(hashed, target_hash):
            print(f"Password found: {candidate}")
            return

threads = []
uppercase_pairs = [string.ascii_uppercase[i:i+2] for i in range(0, len(string.ascii_uppercase), 2)]
for pair in uppercase_pairs:
    thread = threading.Thread(target=check_hash, args=(pair,))
    threads.append(thread)
    thread.start()

for thread in threads:
    thread.join()

print("Brute force task completed")
