/* cygnus-2.96 matched TU. */
/* 0x0035F5F0, CRI SFX: fill destination buffer record idx: the buffer, the frame's width and height
 * (height halved when sfxcnv_IsCnvUpHalf returns 1, stream types 0x21 and 0x101) and the pitch set
 * by MWSFSFX_SetOutBufSize, or the width when that is 0. */
#include "godhand/sfxlib.h"

__attribute__((section(".text.sfxcnv_MakeDstBufInf")))
void sfxcnv_MakeDstBufInf(SfxStm *stm, SfxInf *inf, void *buf, SfxTbl *tbl, int idx)
{
    int pitch;

    tbl->ent[idx].buf = buf;
    tbl->ent[idx].width = inf->width;
    /* cast: sfxcnv_IsCnvUpHalf reads only the stream type, the word at 0x4 */
    if (sfxcnv_IsCnvUpHalf((SfxTypeView *)stm) == 1) {
        tbl->ent[idx].height = inf->height / 2;
    } else {
        tbl->ent[idx].height = inf->height;
    }
    /* Held in a local. Stored in place, a ?: differs in 12 words and an if/else gives 44
     * instructions for 42. */
    if (stm->outPitch != 0)
        pitch = stm->outPitch;
    else
        pitch = inf->width;
    tbl->ent[idx].pitch = pitch;
}
