#include "../include/unistd.h"
#include "../include/time.h"
#include "../include/internal/syscall.h"

// Wait for a current thread for a specific time
unsigned int sleep(unsigned int seconds) {
    const struct timespec remaining = {seconds, 0};
    struct timespec request = {seconds, 0};
    return nanosleep(&remaining, &request);
}
