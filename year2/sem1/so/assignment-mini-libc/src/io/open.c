// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

// Open the file for reading, writing, or both
int open(const char *filename, int flags, ...)
{
	va_list valist;
	long mode = 0;
	va_start(valist, flags);
	mode = va_arg(valist, long);
	va_end(valist);
	int ret = syscall(2, filename, flags, mode);
	if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return ret;
}
