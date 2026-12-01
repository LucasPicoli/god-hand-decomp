/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/MpvHandle.h"

/* Looks ahead in sj for the next start code. If it is a picture header, type
 * gets its coding type, and for a B picture ext and extLen get the user data
 * that follows it, up to the first slice. A missing or cut-off header, or
 * user data with no slice after it, counts a delimiter search error. */
__attribute__((section(".text.sfmpv_PeekNextPicUd")))
void sfmpv_PeekNextPicUd(SjObj *sj, int *type, Sint8 **ext, int *extLen)
{
    SjChunk ck;
    Sint8 *psc;
    Sint8 *ud;
    Sint8 *end;
    int len;

    *type = 0;
    *ext = 0;
    *extLen = 0;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    psc = MPV_SearchDelim(ck.data, ck.len, MPV_DLM_PSC | MPV_DLM_GSC | MPV_DLM_SHC | MPV_DLM_SEC);
    if (psc == 0) {
        D_003EE2F0++;
    } else if (MPV_CheckDelim(psc) & MPV_DLM_PSC) {
        if (ck.len < psc - ck.data + 6) {
            D_003EE2F0++;
        } else {
            *type = D_00459730[(psc[5] >> 3) & 7];
            if (*type == 3) {
                len = ck.data - psc + ck.len;
                ud = MPV_SearchDelim(psc, len, MPV_DLM_UDSC | MPV_DLM_SLICE_TOP);
                if (ud != 0 && (MPV_CheckDelim(ud) & MPV_DLM_UDSC)) {
                    end = MPV_SearchDelim(psc, len, MPV_DLM_SLICE_TOP);
                    if (end == 0) {
                        D_003EE2F0++;
                    } else {
                        *ext = ud;
                        *extLen = end - ud;
                    }
                }
            }
        }
    }
    sj->vt->ungetChunk(sj, 1, &ck);
}
