/* cygnus-2.96 matched TU. */
#include "godhand/MpvDec.h"

typedef struct MpvPara {
    void *src;
    int len;
    MpvWork *w;
} MpvPara;

extern int MEM_Copy(MpvWork *w, void *src, int len);

__attribute__((section(".text.sfmpv_SetMpvHd")))
void sfmpv_SetMpvHd(SftimHn *hn, int rate, MpvPara *para)
{
    MpvDec *m;
    SftimWork *tim;
    int len;
    MpvWork *w;

    m = sfmpv_GetHd(hn);
    if (m == 0 || m->busy != 0)
        return;
    len = para->len;
    if (len > MPV_WORK_LEN)
        len = MPV_WORK_LEN;
    w = &m->work;
    w->size = len;
    tim = &hn->tim;
    MEM_Copy(w, para->src, len);
    if (rate == 0x3FFFF) {
        m->rate = 0;
        m->on = 0;
    } else {
        m->on = 1;
        m->rate = rate * 50;
    }
    m->start = tim->rec[0];
    m->busy = 1;
}
