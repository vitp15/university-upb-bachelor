// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>
#include "../include/internal/essentials.h"

// Copies the string pointed to, by src to dest
char *strcpy(char *destination, const char *source)
{
	char *cpy = destination;
	for (; *source != 0; source++, cpy++) {
		*cpy = *source;
	}
	*cpy = 0;
	return destination;
}

// Copies up to n characters from the string pointed to, by src to dest.
// In a case where the length of src is less than that of n,
// the remainder of dest will be padded with null bytes.
char *strncpy(char *destination, const char *source, size_t len)
{
	char *cpy = destination;
	size_t i = 0;
	for (; *source != 0 && i < len; source++, cpy++, i++) {
		*cpy = *source;
	}
	for(; i <= len && *source == 0; i++) {
		*cpy = 0;
	}
	return destination;
}

// Appends the string pointed to by src to the end of the string pointed
// to by dest
char *strcat(char *destination, const char *source)
{
	char *cpy = destination;
	for (; *cpy != 0; cpy++) {}
	for (; *source != 0; source++, cpy++) {
		*cpy = *source;
	}
	*cpy = 0;
	return destination;
}

// Appends the string pointed to by src to the end of the string pointed
// to by dest up to n characters long.
char *strncat(char *destination, const char *source, size_t len)
{
	char *cpy = destination;
	for (; *cpy != 0; cpy++) {}
	for (size_t i = 0; i < len; source++, cpy++, i++) {
		*cpy = *source;
	}
	*cpy = 0;
	return destination;
}

// Compares the string pointed to, by str1 to the string pointed to by str2.
int strcmp(const char *str1, const char *str2)
{
	int n = MAX(strlen(str1), strlen(str2));
	for (int i = 0; i < n; i++) {
		if (str1[i] == str2[i]) {
			continue;
		}
		return str1[i] - str2[i];
	}
	return 0;
}

// Compares at most the first n bytes of str1 and str2
int strncmp(const char *str1, const char *str2, size_t len)
{
	for (size_t i = 0; i < len; i++) {
		if (str1[i] == str2[i]) {
			continue;
		}
		return str1[i] - str2[i];
	}
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++) {}

	return i;
}

// searches for the first occurrence of the character c
// in the string pointed to by the argument str.
char *strchr(const char *str, int c)
{
	for (; *str != 0; str++) {
		if (*str == c) {
			return (char*) str;
		}
	}
	return NULL;
}

// searches for the last occurrence of the character c
// in the string pointed to, by the argument str.
char *strrchr(const char *str, int c)
{
	char *pos = NULL;
	for (; *str != 0; str++) {
		if (*str == c) {
			pos = (char*) str;
		}
	}
	return pos;
}

// function finds the first occurrence of the substring needle in the string haystack.
// The terminating '\0' characters are not compared.
char *strstr(const char *haystack, const char *needle)
{
	for (size_t i = 0; i < strlen(haystack); i++) {
		for (size_t j = 0; haystack[i + j] == needle[j] && i + j < strlen(haystack); j++) {
			if (needle[j + 1] == 0) {
				return (char*) &haystack[i];
			}
		}
	}
	return NULL;
}

// function finds the last occurrence of the substring needle in the string haystack.
// The terminating '\0' characters are not compared.
char *strrstr(const char *haystack, const char *needle)
{
	char *pos = NULL;
	for (size_t i = 0; i < strlen(haystack); i++) {
		for (size_t j = 0; haystack[i + j] == needle[j] && i + j < strlen(haystack); j++) {
			if (needle[j + 1] == 0) {
				pos = (char*) &haystack[i];
			}
		}
	}
	return pos;
}

// copies num characters from memory area src to memory area dest
void *memcpy(void *destination, const void *source, size_t num)
{
	char *cpy = destination;
	for (size_t i = 0; i < num; source++, cpy++, i++) {
		*(char*) cpy = *(char*) source;
	}
	return destination;
}

// copies n characters from str2 to str1, but for overlapping memory blocks
// memmove() is a safer approach than memcpy()
void *memmove(void *destination, const void *source, size_t num)
{
	const int BUFF_SIZE = num + 1;
	char buffer[BUFF_SIZE];
	for (size_t i = 0; i < num; source++, i++) {
		buffer[i] = *(char*) source;
	}
	for (size_t i = 0; i < num; i++) {
		((char*) destination)[i] = buffer[i];
	}
	return destination;
}

// compares the first num bytes of memory area ptr1 and memory area ptr2
int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	return strncmp((const char*) ptr1, (const char*) ptr2, num);
}

// Copies the value to the first num bytes of the source
void *memset(void *source, int value, size_t num)
{
	for (size_t i = 0; i < num; i++) {
		((char*) source)[i] = value;
	}
	return source;
}
