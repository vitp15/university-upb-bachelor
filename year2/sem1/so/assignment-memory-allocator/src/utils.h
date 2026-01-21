// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <unistd.h>
#include <sys/mman.h>
#include <string.h>
#include "osmem.h"
#include "block_meta.h"

#define MMAP_THRESHOLD      (128 * 1024)
#define PAGE_SIZE           getpagesize()
#define PREALLOC		    (128 * 1024)

typedef struct block_meta* BlockMeta;
typedef struct block_meta block_meta;

size_t get_aligned_size(size_t size);
void init_heap();
BlockMeta find_best(size_t size);
void *alloc(size_t size);
void collapse();
void new_cell_set(size_t size, int status, BlockMeta prev, BlockMeta new);
void *alloc_big(size_t size);
void free_mem(void *ptr);
void *realloc_memory(void *ptr, size_t size);
size_t minim(size_t a, size_t b);
void realloc_on_new_memory(void *ptr, void **ptr_new, size_t size, BlockMeta data);
void slipt_block(BlockMeta data, size_t size);
void expand_last_block(BlockMeta data, size_t size, void *ptr, void **ptr_new);
