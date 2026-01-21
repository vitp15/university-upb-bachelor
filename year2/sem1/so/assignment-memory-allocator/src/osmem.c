// SPDX-License-Identifier: BSD-3-Clause

#include "utils.h"

// allocates the requested memory and returns a pointer to it
void *os_malloc(size_t size) {
	if (size == 0) {
		return NULL;
	} else if (size < MMAP_THRESHOLD - get_aligned_size(sizeof(block_meta))) {
		return alloc(size);
	} else {
		return alloc_big(size);
	}
}

// free allocated memory by malloc calloc or realloc
void os_free(void *ptr) {
	free_mem(ptr);
}

// allocates the requested memory and returns a pointer to it
// set all allocated memory to 0
void *os_calloc(size_t nmemb, size_t size) {
	void *ptr = NULL;
	if (size * nmemb == 0) {
		return ptr;
	} else if (size * nmemb < (size_t) PAGE_SIZE - get_aligned_size(sizeof(block_meta))) {
		ptr = alloc(nmemb * size);
	} else {
		ptr = alloc_big(nmemb * size);
	}
	memset(ptr, 0, get_aligned_size(nmemb * size));
	return ptr;
}

// attempts to resize the memory block pointed to by ptr that
// was previously allocated with a call to malloc or calloc
void *os_realloc(void *ptr, size_t size) {
	if (ptr == NULL) {
		return os_malloc(size);
	} else if (size == 0) {
		os_free(ptr);
		return NULL;
	} else {
		return realloc_memory(ptr, size);
	}
}
