/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/MpvHandle.h"

/* Counts a B or P picture that the MPV empty-picture check accepts and returns nonzero for it
 * (ptype 3 is B, 2 is P; any other gives 0). Returns 0 without checking while condition 7 is
 * set. */
__attribute__((section(".text.sfmpv_IsEmptyBpic")))
int sfmpv_IsEmptyBpic(SftimHn *hn, int ptype, SjChunk *ck)
{
    int r;
    SfdErr *cnt;
    SfdMvInf *mv;

    if (GetArrayElemA0C_35A1C8(hn, 7) != 0) {
        return 0;
    }
    mv = &hn->mv;
    cnt = &hn->errInf;
    if (ptype == 3) {
        r = MPV_IsEmptyBpic(ck->data, ck->len, mv->f08 * mv->f0C);
        if (r != 0) {
            cnt->nEmptyB++;
        }
    } else if (ptype == 2) {
        r = MPV_IsEmptyPpic(ck->data, ck->len, mv->f08 * mv->f0C);
        if (r != 0) {
            cnt->nEmptyP++;
        }
    } else {
        r = 0;
    }
    return r;
}
