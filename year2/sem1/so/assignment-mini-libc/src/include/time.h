#pragma once

struct timespec {
	long long tv_sec;  /* seconds */
	long tv_nsec;  /* nanoseconds */
};

int nanosleep(const struct timespec *t1, struct timespec *t2);
