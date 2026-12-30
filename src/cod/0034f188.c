/* cygnus-2.96 matched TU. */

/* cygnus-2.96 matched TU. */
#include "godhand/criSjIf.h"

extern void MEM_Copy(void *src, void *dst, int size);   /* MEM_Copy */

__attribute__((section(".text.sfmps_ExecCopySj")))
int sfmps_ExecCopySj(SjObj *mps, void *dst, int len)
{
    SjChunk blk;

    mps->vt->getChunk(mps, 0, len, &blk);
    MEM_Copy(blk.data, dst, blk.len);
    mps->vt->putChunk(mps, 1, &blk);
    return blk.len;
}
