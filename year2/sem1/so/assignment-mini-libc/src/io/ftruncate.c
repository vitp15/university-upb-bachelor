// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include "../include/internal/types.h"

// Truncates the file indicated by the open file descriptor
// fildes to the indicated length
int ftruncate(int fd, off_t length)
{
	int ret = syscall(__NR_ftruncate, fd, length);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
