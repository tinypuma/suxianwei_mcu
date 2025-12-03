/* See LICENSE of license details. */
#include <errno.h>
#include <gc9005.h>

#undef errno
extern int errno;

__WEAK int _close(int fd)
{
    errno = EBADF;
    return -1;
}
