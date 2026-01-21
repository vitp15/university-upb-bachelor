// SPDX-License-Identifier: BSD-3-Clause

#include "utils.h"

// get size alignet to 8 bytes
size_t get_aligned_size(size_t size) {
    return size % 8 ? size + 8 - size % 8 : size;
}

// get minim from a and b
size_t minim(size_t a, size_t b) {
    return a < b ? a : b;
}
