/* cygnus-2.96: Sofdec end-code check: latch the end flag and offset on an end code, finish the stream
 * on an effective end code, and say whether more data is needed. */
#include "godhand/MpsDec.h"
#include "godhand/sftim.h"

extern int SFBUF_GetRTot(SftimHn *w, int arg);
extern int sfmps_IsEffectiveEndcode(SftimHn *w, int code);
extern void sfmps_ShortSupply(SftimHn *w, int *out);

__attribute__((section(".text.sfmps_ChkSupply")))
int sfmps_ChkSupply(SftimHn *w, unsigned char *buf, int len, int len2)
{
    SfdChIds *s = &w->ch;
    SfdSjTbl *c = s->sjTbl;
    int arg = s->sj;
    int code;
    int r;

    if (len >= 4) {
        code = MPS_CheckDelim(buf);
        if (code == MPS_DELIM_END) {
            if (s->ofs < 0)
                s->ofs = SFBUF_GetRTot(w, arg) + 4;
            c->f3C = 1;
        } else if (code != 0) {
            c->f3C = 0;
        }
    } else {
        code = 0;
    }
    if (sfmps_IsEffectiveEndcode(w, code)) {
        sfmps_SetTermDst(w, 1);
        return 0;
    }
    if (len2 < 4) {
        sfmps_ShortSupply(w, &r);
        if (r != 0)
            return 0;
    }
    if (len >= 0x40)
        return 1;
    if (code != MPS_DELIM_PACK && code != MPS_DELIM_PES)
        return 1;
    sfmps_ShortSupply(w, 0);
    return 0;
}
