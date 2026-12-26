/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/criStm.h"
#include "godhand/mwPlyOpen.h"

extern char D_004530A0[];
extern char D_004530C8[];
extern int func_0032FA68(unsigned char *p);
extern int aixsjd_parse_packet_header(Sint8 *p, int len, AixHdr *hdr);

/* Demultiplexes up to info.nOut AIX packets from the input stream journal into
 * the per-track output stream journals, handling end-of-phrase ('AIXE') markers. */
__attribute__((section(".text.func_0032FC38")))
int func_0032FC38(AixDmx *dmx)
{
    AixHdr hdr;
    SjChunk ck;
    SjChunk ck2;
    SjChunk dst;
    SjChunk skip;
    SjObj *sj;
    SjObj **out;
    int nOut;
    int i;
    int ret;
    int pos;
    int ch;
    int copied;

    ret = -3;
    sj = dmx->sj;
    out = dmx->out;
    nOut = dmx->info.nOut;

    for (i = 0; i < nOut; i++) {
        sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        pos = 0;
        while (pos < ck.len) {
            if (func_0032FA68((unsigned char *)(ck.data + pos)) != 0) {
                break;
            }
            pos++;
        }
        if (pos > 0) {
            SJ_SplitChunk(&ck, pos, &ck, &skip);
            sj->vt->ungetChunk(sj, 1, &skip);
            sj->vt->putChunk(sj, 0, &ck);
            sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        }
        if ((unsigned int)ck.len < 0x10) {
            sj->vt->ungetChunk(sj, 1, &ck);
            return ret;
        }
        if (aixsjd_parse_packet_header(ck.data, ck.len, &hdr) == 0) {
            sj->vt->ungetChunk(sj, 1, &ck);
            return ret;
        }
        if (hdr.f0 == 0x41495845) {
            for (pos = 8; pos < ck.len; pos++) {
                if (func_0032FA68((unsigned char *)(ck.data + pos)) != 0) {
                    break;
                }
            }
            SJ_SplitChunk(&ck, pos, &ck, &ck2);
            sj->vt->putChunk(sj, 0, &ck);
            sj->vt->ungetChunk(sj, 1, &ck2);
            if (sj->vt->getNumData(sj, 1) <= 0) {
                dmx->more = 0;
            }
            if (dmx->more == 0) {
                dmx->stat = 3;
            }
            return ret;
        }
        if (ck.len < hdr.f4 + 8) {
            sj->vt->ungetChunk(sj, 1, &ck);
            return ret;
        }
        ch = hdr.f8;
        if (ch >= dmx->nOutMax) {
            Obj33F8_Tramp_0033F130_FCB0(D_004530A0);
            sj->vt->ungetChunk(sj, 1, &ck);
            dmx->stat = 4;
            return ret;
        }
        if (out[ch]->vt->getNumData(out[ch], 0) < hdr.fA) {
            sj->vt->ungetChunk(sj, 1, &ck);
            return ret;
        }
        ret = hdr.fC;
        SJ_SplitChunk(&ck, hdr.f4 + 8, &ck, &ck2);
        sj->vt->ungetChunk(sj, 1, &ck2);
        SJ_SplitChunk(&ck, 0x10, &ck, &ck2);
        sj->vt->putChunk(sj, 0, &ck);
        if (ck2.len < hdr.fA) {
            Obj33F8_Tramp_0033F130_FCB0(D_004530C8);
            sj->vt->ungetChunk(sj, 1, &ck2);
            sj->vt->ungetChunk(sj, 1, &ck);
            dmx->stat = 4;
            return ret;
        }
        for (copied = 0; copied < hdr.fA; copied += dst.len) {
            out[ch]->vt->getChunk(out[ch], 0, ck2.len - copied, &dst);
            func_003A5148(dst.data, ck2.data + copied, dst.len);
            out[ch]->vt->putChunk(out[ch], 1, &dst);
        }
        sj->vt->putChunk(sj, 0, &ck2);
        dmx->total += ck2.len + 0x10;
    }

    return ret;
}
