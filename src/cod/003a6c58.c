/* sn-2.95.3-136 matched TU. */

#include "godhand/newlibStdio.h"

/* newlib libc/stdio/sprintf.c -- sprintf. */
__attribute__((section(".text.func_003A6C58")))
int func_003A6C58(char *buf, const char *fmt, ...) {
    int ret;
    FILE f;

    f._p = (unsigned char *)buf;
    f._w = 0x7FFFFFFF;
    f._flags = __SSTR | __SWR;
    f._bf._base = (unsigned char *)buf;
    f._bf._size = 0x7FFFFFFF;
    f._data = _REENT;
    ret = vfprintf(&f, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
    *f._p = 0;
    return ret;
}
