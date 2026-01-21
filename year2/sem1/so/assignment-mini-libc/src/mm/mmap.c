// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>
#include "../include/internal/types.h"

// Verified on wsl and Ubuntu VM, syscall mmap return
// these memory address in case of concrete errors
const quad_t EBADF_MEM = 0xfffffffffffffff7;
const quad_t EINVAL_MEM = 0xffffffffffffffea;

// creates a new mapping in the virtual address space of the calling process
void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	void* ret = (void*) syscall(__NR_mmap, addr, length, prot, flags, fd, offset);
	if ((quad_t) ret == EBADF_MEM) {
		errno = EBADF;
		return MAP_FAILED;
	} else if ((quad_t) ret == EINVAL_MEM) {
		errno = EINVAL;
		return MAP_FAILED;
	}
	return ret;
}

// expands (or shrinks) an existing memory mapping,
// potentially moving it at the same time
void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	void* ret = (void*) syscall(__NR_mremap, old_address, old_size, new_size, flags);
	if ((quad_t) ret == EBADF_MEM) {
		errno = EBADF;
		return MAP_FAILED;
	} else if ((quad_t) ret == EINVAL_MEM) {
		errno = EINVAL;
		return MAP_FAILED;
	}
	return ret;
}

// remove any mappings for those entire
// pages containing any part of the address space of the process
// starting at addr and continuing for length bytes
int munmap(void *addr, size_t length)
{
	int ret = syscall(__NR_munmap, addr, length);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
