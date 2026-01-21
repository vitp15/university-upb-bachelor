// SPDX-License-Identifier: BSD-3-Clause

#include "utils.h"

BlockMeta heap = NULL;

// init heap prealloc 128kb on them
void init_heap() {
    void *ptr = sbrk(PREALLOC);
    DIE(ptr == MAP_FAILED, "error when tring to expand heap");
    BlockMeta prev = heap;
    heap = (BlockMeta) ptr;
    heap->size = PREALLOC - get_aligned_size(sizeof(block_meta));
    heap->status = STATUS_FREE;
    if (!prev) {
        heap->next = NULL;
        heap->prev = heap;
    } else {
        heap->next = prev;
        heap->prev = prev->prev;
        prev->prev = heap;
    }
}

// find the best BlockMEta for requested memory if they exist
BlockMeta find_best(size_t size) {
    if (heap == NULL || heap->status == STATUS_MAPPED) {
        init_heap();
    } else {
        collapse();
    }
    BlockMeta best = NULL;
    size_t best_size = 0;
    for (BlockMeta parc = heap; parc != NULL && parc->status != STATUS_MAPPED; parc = parc->next) {
        if (parc->status == STATUS_FREE) {
            size_t disponible = parc->size;
            if (disponible >= size && (disponible - size < best_size - size || best_size == 0)) {
                best_size = disponible;
                best = parc;
            }
        }
    }
    return best;
}

// alloc requested memory in a existing block or in a new if
// no free blocks for requested memory
void *alloc(size_t size) {
    BlockMeta best = find_best(size);
    if (!best) {
        BlockMeta parc = NULL;
        for (parc = heap; parc->next != NULL && parc->next->status != STATUS_MAPPED; parc = parc->next);
        if (parc->status == STATUS_FREE) {
            best = parc;
            sbrk(get_aligned_size(size - parc->size));
            DIE((void*) best == MAP_FAILED, "error when tring to expand heap");
            best->size += get_aligned_size(size - parc->size);
            best->status = STATUS_ALLOC;
        } else {
            best = (BlockMeta) sbrk(get_aligned_size(size) + get_aligned_size(sizeof(block_meta)));
            DIE((void*) best == MAP_FAILED, "error when tring to expand heap");
            new_cell_set(get_aligned_size(size), STATUS_ALLOC, parc, best);
        }
    } else {
        if (best->size - get_aligned_size(size) > sizeof(block_meta)) {
            BlockMeta new = (void*) best + get_aligned_size(sizeof(block_meta)) + get_aligned_size(size);
            new_cell_set(best->size - get_aligned_size(size) - get_aligned_size(sizeof(block_meta)),
                                                                                STATUS_FREE, best, new);
            best->size = get_aligned_size(size);
        }
        best->status = STATUS_ALLOC;
    }
    return (void*) best + get_aligned_size(sizeof(block_meta));
}

// alloc memory with mmap
void *alloc_big(size_t size) {
    BlockMeta new = mmap(NULL, get_aligned_size(size) + get_aligned_size(sizeof(block_meta)),
                        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    DIE((void*) new == MAP_FAILED, "error when tring to allocate memory with mmap");
    new->status = STATUS_MAPPED;
    new->size = get_aligned_size(size);
    new->next = NULL;
    if (!heap) {
        heap = new;
    } else {
        new->prev = heap->prev;
        heap->prev->next = new;
    }
    heap->prev = new;
    return (void*) new + get_aligned_size(sizeof(block_meta));
}

// set new cell of BlockMeta after prev cell
void new_cell_set(size_t size, int status, BlockMeta prev, BlockMeta new) {
    new->size = size;
    new->status = status;
    new->next = prev->next;
    new->prev = prev;
    if (prev->next) {
        prev->next->prev = new;
    }
    if (prev == heap->prev) {
        heap->prev = new;
    }
    prev->next = new;
}

// collapse free blocks in list
void collapse() {
    for (BlockMeta parc = heap; parc->next != NULL && parc->next->status != STATUS_MAPPED;) {
        if (parc->status == STATUS_FREE && parc->next->status == STATUS_FREE) {
            parc->size += (parc->next->size + get_aligned_size(sizeof(block_meta)));
            parc->next = parc->next->next;
            if (!parc->next) {
                heap->prev = parc;
            } else {
                parc->next->prev = parc;
            }
        } else {
            parc = parc->next;
        }
    }
}

// free alocated memory
void free_mem(void *ptr) {
    if (!ptr) {
        return;
    }
    BlockMeta to_free = (BlockMeta) (ptr - get_aligned_size(sizeof(block_meta)));
	if (to_free->status == STATUS_ALLOC) {
		to_free->status = STATUS_FREE;
	} else if (to_free->status == STATUS_MAPPED) {
		to_free->prev->next = to_free->next;
		if (heap == to_free) {
			heap = NULL;
		} else if (to_free->next) {
			to_free->next->prev = to_free->prev;
		} else {
			heap->prev = to_free->prev;
		}
		int succes = munmap(to_free, to_free->size + get_aligned_size(sizeof(block_meta)));
        DIE(succes == -1, "free with munmap failed");
	}
	ptr = NULL;
}

// realloc memory from ptr with new size "size"
void *realloc_memory(void *ptr, size_t size) {
    BlockMeta data = (BlockMeta) (ptr - get_aligned_size(sizeof(block_meta)));
    void *ptr_new = NULL;
    if (size < MMAP_THRESHOLD - get_aligned_size(sizeof(block_meta))
                                    && data->status != STATUS_FREE) {
        if (data->status == STATUS_MAPPED) {
            realloc_on_new_memory(ptr, &ptr_new, size, data);
        } else if (data->status == STATUS_ALLOC) {
            if (get_aligned_size(size) <= data->size) {
                ptr_new = ptr;
                slipt_block(data, size);
            } else if (data->next) {
                while (1) {
                    if (data->next && data->next->status == STATUS_FREE) {
                        data->size += (data->next->size + get_aligned_size(sizeof(block_meta)));
                        data->next = data->next->next;
                        if (!data->next) {
                            heap->prev = data;
                        } else {
                            data->next->prev = data;
                        }
                        if (get_aligned_size(size) <= data->size) {
                            ptr_new = ptr;
                            slipt_block(data, size);
                            break;
                        }
                    } else if (!data->next) {
                        expand_last_block(data, size, ptr, &ptr_new);
                        break;
                    } else {
                        realloc_on_new_memory(ptr, &ptr_new, size, data);
                        data->status = STATUS_FREE;
                        break;
                    }
                }
            } else {
                expand_last_block(data, size, ptr, &ptr_new);
            }
        }
	} else if (data->status != STATUS_FREE) {
		ptr_new = alloc_big(size);
        memcpy(ptr_new, ptr, minim(size, data->size));
        os_free(ptr);
	}
    return ptr_new;
}

// realloc on new memory position
void realloc_on_new_memory(void *ptr, void **ptr_new, size_t size, BlockMeta data) {
    *ptr_new = alloc(size);
    memcpy(*ptr_new, ptr, minim(data->size, size));
    os_free(ptr);
}

// slipt memory block
void slipt_block(BlockMeta data, size_t size) {
    if ((int) get_aligned_size(size) < (int) (data->size - get_aligned_size(sizeof(block_meta)))) {
        BlockMeta new = (void*) data + get_aligned_size(sizeof(block_meta)) + get_aligned_size(size);
        new_cell_set(data->size - get_aligned_size(size) - get_aligned_size(sizeof(block_meta)),
                                                                            STATUS_FREE, data, new);
        data->size = get_aligned_size(size);
    }
}

// expand last block to be in total with size "size"
void expand_last_block(BlockMeta data, size_t size, void *ptr, void **ptr_new) {
    void *p = sbrk(get_aligned_size(size - data->size));
    DIE((void*) p == MAP_FAILED, "error when tring to expand heap");
    *ptr_new = ptr;
    data->size += get_aligned_size(size - data->size);
}
