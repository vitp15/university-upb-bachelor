// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

// Tells the operating system that you are done with a file descriptor
// and closes the file pointed by the file descriptor
int close(int fd)
{
	int ret = syscall(__NR_close, fd);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
