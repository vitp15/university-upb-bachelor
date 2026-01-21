#include "../include/time.h"
#include "../include/internal/syscall.h"
#include "../include/errno.h"

// Suspend the execution of the program for a specific
// amount of time for nanoseconds
int nanosleep(const struct timespec *t1, struct timespec *t2) {
    int ret = syscall(__NR_nanosleep, t1, t2);
    if (ret < 0) {
		errno = -ret;
		return -1;
	}
	return 0;
}
