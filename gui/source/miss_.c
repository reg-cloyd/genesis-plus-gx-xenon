/* stat() and the malloc locks that used to live here are now part of libxenon */
#include <time/time.h>

void usleep(int i) {
    udelay(i);
}
