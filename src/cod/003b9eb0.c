/* cygnus-2.96: AC3CNV_Create, takes a free 0x3C-byte work record for a buffer of at least 0x1800 bytes and
 * marks it in use. */
#include "godhand/globals.h"
#include "godhand/ac3Hdr.h"
#include "godhand/newlibString.h"
extern Ac3CnvWork *ac3cnv_alloc_hndl(void);
extern void ac3cnv_reset(Ac3CnvWork *w);

__attribute__((section(".text.AC3CNV_Create")))
Ac3CnvWork *AC3CNV_Create(void *buf, int size)
{
    Ac3CnvWork *w;

    if (buf == 0) {
        func_003B9DE0(D_00460888);
        return 0;
    }
    if (size < 0x1800) {
        func_003B9DE0(D_004608B0);
        return 0;
    }
    w = ac3cnv_alloc_hndl();
    if (w != 0) {
        func_003A52F0(w, 0, 0x3C);
        ac3cnv_reset(w);
        w->buf = buf;
        w->size = size;
        w->state = 2;
        w->used = 1;
    }
    return w;
}
