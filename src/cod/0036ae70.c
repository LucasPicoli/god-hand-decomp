/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"
#include "godhand/mpvBits.h"

/* Decodes a group of pictures header: the time code and the closed GOP
 * and broken link flags. */
__attribute__((section(".text.mpvhdec_DecGscSj")))
int mpvhdec_DecGscSj(MpvHandle *hn, SjObj *sj)
{
    SjChunk tail;
    MpvPicAtr *atr;
    SjChunk *ck;
    char *p;
    char *end;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    unsigned int tc;
    atr = &hn->picAtr;
    ck = &hn->ck;
    hn->cur = MPV_UDCH_GSC;
    atr->f30++;
    hn->unk3FC = 0;
    hn->unk400 = 0;
    atr->unk68 = 0;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, ck);
    p = (char *)((int)ck->data & ~3);
    bitpos = ((int)ck->data - (int)p) * 8;
    p += 4;
    MPV_LOADW(nxt);
    mpvAlignP(&acc, nxt, bitpos);
    MPV_LOADW(nxt);
    MPV_GETBITS(tc, 25);
    atr->pic = tc & 0x3F;
    tc >>= 6;
    atr->sec = tc & 0x3F;
    tc >>= 7;
    atr->min = tc & 0x3F;
    tc >>= 6;
    atr->hour = tc & 0x1F;
    atr->drop = tc >> 5;
    MPV_GETBIT(hn->d);
    MPV_GETBIT(hn->e);
    end = p + ((bitpos + 7) >> 3);
    end -= 8;
    SJ_SplitChunk(ck, end - (char *)hn->ck.data, ck, &tail);
    sj->vt->putChunk(sj, 0, ck);
    sj->vt->ungetChunk(sj, 1, &tail);
    return 0;
}
