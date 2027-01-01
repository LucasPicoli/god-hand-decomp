/* cygnus-2.96 matched TU. */
#include "godhand/sfbufCnt.h"
#include "godhand/sftim.h"
#include "godhand/MpvHandle.h"

/* How much of the video ring can be decoded: *dist bytes, and in *code the delimiter at its start;
 * *flag is 1 when data comes before the first delimiter. */
__attribute__((section(".text.sfmpv_GetActiveSize")))
int sfmpv_GetActiveSize(SftimHn *h, int *dist, int *code, int *flag)
{
    SfdRbSpan cur;
    int delim;
    Sint8 *pos;
    Sint8 *end;
    int kind;
    int ch;
    int r;
    int d;
    Sint8 *p;
    ch = h->mpv.ch;
    *dist = 0;
    *code = 0;
    *flag = 0;
    r = SFBUF_RingGetRead(h, ch, &cur);
    if (r != 0)
        return r;
    if (cur.len0 == 0)
        return 0;
    p = sfmpv_SearchDelim(&cur,
                          MPV_DLM_SEC | MPV_DLM_SHC | MPV_DLM_GSC | MPV_DLM_PSC | MPV_DLM_SLICE_TOP,
                          &delim);
    if (p != cur.ptr0) {
        if (p != 0) {
            *dist = sfmpv_CalcDistance(&cur, p);
        } else {
            d = cur.len0 + cur.len1 - 3;
            if (d < 0)
                d = 0;
            *dist = d;
        }
        if (*dist > 0)
            *flag = 1;
        return 0;
    }
    *dist = 4;
    *code = delim;
    if (delim & MPV_DLM_SEC)
        return 0;
    SFBUF_RingGetDlm(h, ch, &pos, &end);
    if (sfmpv_NeedSafeDlmRefresh(&cur, delim, pos)) {
        Sint8 *e;
        pos = 0;
        if (cur.len1 == 0)
            e = cur.ptr0 + cur.len0;
        else
            e = cur.ptr1 + cur.len1;
        if (end != e) {
            end = e;
            /* (MpvDelim *): sfmpv_BsearchDelim writes the delimiter bits there. kind is int: the
             * switch below compares it signed (slti, 0x350E8C). */
            pos = sfmpv_BsearchDelim(&cur,
                                     MPV_DLM_SEC | MPV_DLM_SHC | MPV_DLM_GSC | MPV_DLM_PSC,
                                     (MpvDelim *)&kind);
            SFBUF_RingSetDlm(h, ch, pos, end);
        }
    }
    if (pos == 0)
        return sfmpv_CheckViBufSiz(h);
    kind = MPV_CheckDelim((unsigned char *)pos);
    switch (kind) {
    case MPV_DLM_GSC:
        if (delim & MPV_DLM_SHC) {
            p = sfmpv_SearchDelim(&cur, MPV_DLM_GSC, &delim);
            if (p == 0 || p == pos)
                return sfmpv_CheckViBufSiz(h);
        }
        break;
    case MPV_DLM_PSC:
        if (delim & (MPV_DLM_SHC | MPV_DLM_GSC)) {
            p = sfmpv_SearchDelim(&cur, MPV_DLM_PSC, &delim);
            if (p == 0 || p == pos)
                return sfmpv_CheckViBufSiz(h);
        }
        break;
    case MPV_DLM_SHC:
    case MPV_DLM_SEC:
        break;
    }
    *dist = sfmpv_CalcDistance(&cur, pos);
    return 0;
}
