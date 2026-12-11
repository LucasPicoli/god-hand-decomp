#include "godhand/sceMpeg.h"

/* Sets pool->cur back to pool->start and returns it. */
__attribute__((section(".text.func_0039ADD0")))
int func_0039ADD0(MpegPool *pool) {
    pool->cur = pool->start;
    return pool->start;
}
