// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

// Allocates the requested memory and returns a pointer to it
void *malloc(size_t size)
{
	void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	mem_list_add(ptr, size);
	return mem_list_head.prev->start;
}

// Allocates the requested memory and set them to 0 and returns a pointer to it
void *calloc(size_t nmemb, size_t size)
{
	malloc(nmemb * size);
	memset(mem_list_head.prev->start, 0, mem_list_head.prev->len);
	return mem_list_head.prev->start;
}

// Deallocates the memory previously allocated
void free(void *ptr)
{
	struct mem_list *item = mem_list_find(ptr);
	size_t len = item->len;
	mem_list_del(ptr);
	munmap(ptr, len);
}

// attempts to resize the memory block pointed to by ptr
// that was previously allocated
void *realloc(void *ptr, size_t size)
{
	struct mem_list *item = mem_list_find(ptr);
	void *ret = mremap(ptr, item->len, size, MREMAP_MAYMOVE);
	item->start = ret;
	return item->start;
}

// realloc memory for an arrayof nmemb
void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	return realloc(ptr, nmemb * size);
}
