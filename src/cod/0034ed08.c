/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern int sfmps_AutoVchPlay(SftimHn *hn, int t);
extern void SFMPVP_Unput(void *hn, int n);

__attribute__((section(".text.sfmps_CopyVideo")))
int sfmps_CopyVideo(SftimHn *hn, int t, char *data, int len, long pts)
{
    SfdChIds *sub;
    SfdSjTbl *mv;
    int vch;
    int cur;
    int r;

    if (GetArrayElemA0C_35A1C8(hn, 5) == 0) return 1;
    sub = &hn->ch;
    mv = (SfdSjTbl *)sub->sjTbl;
    if (mv->playVch == -1) {
        mv->playVch = sfmps_AutoVchPlay(hn, t);
    }
    if (mv->firstVch == -1) {
        mv->firstVch = t;
    }
    vch = GetArrayElemA0C_35A1C8(hn, 0x1D);
    if (vch != -1) {
        if (GetArrayElemA0C_35A1C8(hn, 0x37) != 0) {
            cur = mv->playVch;
            if (t >= mv->curVch) goto store;
        } else {
            cur = mv->playVch;
            if (t != mv->firstVch) goto store;
        }
        if (cur != vch && len >= 4 && data[0] == 0 && data[1] == 0
            && (unsigned char)data[2] == 1
            && ((unsigned char)data[3] == 0xB3 || (unsigned char)data[3] == 0xB8)) {
            mv->playVch = vch;
            cur = vch;
        }
    } else {
        cur = mv->playVch;
    }
store:
    mv->curVch = t;
    if (cur != t) return 1;
    len = SFMPVP_Put(hn, data, len);
    if (len <= 0) return 0;
    r = sfmps_CopyDstBuft(hn, sub->video, data, len, pts);
    if (r != 1) {
        SFMPVP_Unput(hn, len);
    } else {
        /* (Sint8 *): the start code search takes signed bytes */
        SFMPVP_SearchPsc(hn, (Sint8 *)data, len);
    }
    return r;
}
