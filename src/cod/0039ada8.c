/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

__attribute__((section(".text.func_0039ADA8")))
void func_0039ADA8(MpegPool *pool, unsigned int base, unsigned int size)
{
    pool->size = size;
    pool->base = base;
    pool->cur = base;
    pool->start = base;
}
