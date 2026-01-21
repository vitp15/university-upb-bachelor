// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include "../include/internal/types.h"

// Cause the regular file named by path or referenced by fd
// to be truncated to a size of precisely length bytes
int truncate(const char *path, off_t length)
{
	int ret = syscall(__NR_truncate, path, length);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
