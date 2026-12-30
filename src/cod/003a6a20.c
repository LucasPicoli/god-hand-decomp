/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibStdio.h"

__attribute__((section(".text.func_003A6A20")))
int func_003A6A20(const char *fmt, ...) {
    char *ap = (char *)__builtin_next_arg(fmt) - 0x38;
    /* (int *): the fields are read and written by raw offset here; typed ones change the code */
    int *r = (int *)D_003FA62C;
    int stream = *(int *)((char *)r + 0x8);
    *(int **)((char *)stream + 0x54) = r;
    /* (FILE **): the stream at 0x8, read the same way */
    return vfprintf(*(FILE **)((char *)D_003FA62C + 0x8), fmt, ap);
}
