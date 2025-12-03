/* See LICENSE of license details. */
#include <gc9005.h>
#include <unistd.h>

__WEAK int _isatty(int fd)
{
    return 1;
}
