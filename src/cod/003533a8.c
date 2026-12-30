#include "godhand/sftim.h"

typedef struct SfdPlyFrm {
    char unk0[0x18];
    int kind;           /* 0x18 */
} SfdPlyFrm;

extern int MPV_GetLinkFlg(void *dec, int *eos, int *term);

__attribute__((section(".text.sfmpv_UpdateDefect")))
void sfmpv_UpdateDefect(SftimHn *ply, SfdPlyFrm *frm, int mode)
{
    SfdWork *s = ply->mpv.work;
    void *dec = s->dec;
    int stat = s->f74;
    int eos, term;

    if (s->f110 != 0) {
        MPV_GetLinkFlg(dec, &eos, &term);
        if (eos == 1) {
            stat = 5;
        } else {
            /* 0xE48: the word SfdWork's link test skips on, inside the timing work */
            if (ply->tim.rec[5].valid == 0) {
                int v = GetArrayElemA0C_35A1C8(ply, 0x49);
                if (v == 1)
                    term = v;
            }
            if (term == 1)
                stat = 2;
        }
    }
    if (mode == 1) {
        if ((unsigned int)(frm->kind - 1) < 2)
            stat = 2;
    } else if (stat == 2) {
        stat = 3;
    } else if (stat == 3) {
        stat = 5;
    }
    s->f74 = stat;
}
