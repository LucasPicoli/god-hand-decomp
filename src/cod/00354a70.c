/* cygnus-2.96: sfmpv_InitFrmObj, initialises n pictures of the frame pool, each with its
 * buffer from buf[]. */
#include "godhand/sftim.h"

extern void SFTIM_InitTtu(void *p, int a);
extern void sfmpv_InitPicAtr(void *p);

__attribute__((section(".text.sfmpv_InitFrmObj")))
void sfmpv_InitFrmObj(SfdFrm *s, char **buf, int n)
{
    char **p;
    int cnt;

    if (n > 0) {
        p = buf;
        cnt = n;
        do {
            s->h.w[0] = 0;
            s->h.w[1] = 0;
            cnt--;
            SFTIM_InitTtu(&s->rec, 0);
            s->buf = *p++;
            s->time = 0;
            s->unit = 1;
            s->x = 0;
            s->y = 0;
            s->f48 = 0;
            s->ptsTime = 0;
            s->dispTime = 0;
            s->id = -1;
            sfmpv_InitPicAtr(&s->pic);
            s->count = 0;
            s++;
        } while (cnt != 0);
    }
}
