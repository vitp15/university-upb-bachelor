// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include "../include/internal/types.h"

// Change the location of the read/write pointer of a file descriptor
off_t lseek(int fd, off_t offset, int whence)
{
	off_t ret = syscall(__NR_lseek, fd, offset, whence);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return ret;
}
