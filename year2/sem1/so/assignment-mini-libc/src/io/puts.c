#include <stdio.h>
#include "../include/string.h"
#include "../include/internal/io.h"

// Writes a string to stdout up to but not including the null character.
// A newline character is appended to the output
int puts(const char *str) {
    int len = strlen(str);
    const int BUFF_SIZE = len + 2;
    char buffer[BUFF_SIZE];
    strcpy(buffer, str);
    buffer[len] = 10;
    buffer[len + 1] = 0;
    return write(1, buffer, len + 1);
}
