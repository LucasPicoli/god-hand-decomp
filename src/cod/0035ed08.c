/* cygnus-2.96 matched TU. */
/* 0x35ED08, 160 bytes, SFX tables: whether the conversion table has to be rebuilt for a
 * table mode. */
#include "godhand/sfxlib.h"

__attribute__((section(".text.sfxcnv_IsNeedUpdateTbl")))
int sfxcnv_IsNeedUpdateTbl(SfxCtx *sfx, unsigned int mode)
{
    int need = 1;

    if (sfx->unk34 == 100)
        return 0;
    if (sfx->unk34 == mode) {
        /* case 100 shows in the code only as retail's compare tree (0x35ED30 to 0x35ED70). gcc
         * builds a jump table when the cases span little: with 70 as the last case or with none
         * past 21 it does, 31 for 40 instructions; with 80 or more it gives retail's tree. 100 is
         * the value the caller func_0035EBB0 bounds its own switch with (0x35EBE4). */
        switch (mode) {
        case 0:
            break;
        case 1:
            need = 0;
            break;
        case 2:
            /* cast: the context holds the handle as an int */
            if (func_0036CC78((void *)sfx->unk30) != 1)
                need = 0;
            break;
        case 4:
        case 5:
        case 21:
            need = 0;
            break;
        case 100:
            break;
        }
    }
    return need;
}
