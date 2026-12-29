#include "godhand/mwsfd.h"
extern int SFBUF_GetRTot(SftimHn *hn, int index);

__attribute__((section(".text.sfmpv_FixedForSeek")))
void sfmpv_FixedForSeek(SftimHn *hn)
{
    SfdMpvStg *mpv = &hn->mpv;
    SftimRec *cur = &hn->tim.rec[2];
    int ch = mpv->ch;

    if (mpv->seekOfs < 0)
        mpv->seekOfs = SFBUF_GetRTot(hn, ch) + 4;
    if (cur->time < 0)
        *cur = hn->tim.rec[1];
}
