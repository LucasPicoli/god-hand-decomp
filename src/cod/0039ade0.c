/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

/* Takes size bytes aligned to align from pool and returns their address; when
 * they don't fit, reports D_0045E588 through m and returns 0. */
__attribute__((section(".text._sceMpegAlalcAlloc")))
int _sceMpegAlalcAlloc(void *m, MpegPool *pool, unsigned int size, unsigned int align) {
    unsigned int q, sz;
    q = (pool->cur + align - 1) / align;
    sz = q * align;
    if (pool->base + pool->size < sz + size) {
        _sceMpegError(m, D_0045E588);
        return 0;
    }
    pool->cur = sz + size;
    return sz;
}

__attribute__((section(".text.func_003ADF50")))
int func_003ADF50(int *a0, int a1)
{
    int v1;
    D_0077DB88 = 0;
    v1 = func_003B0388(a1);
    if (v1 == -1) {
        if (D_0077DB88 != 0) {
            *a0 = D_0077DB88;
        }
    }
    return v1;
}
