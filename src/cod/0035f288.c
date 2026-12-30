/* cygnus-2.96: sfxcnv_MakeCftSrcBuf, fills a frame info block from a picture source; type 2 is reported as
 * type 1, type 3 also carries two half-height chroma planes. */
#include "godhand/sfxlib.h"
#include "godhand/globals.h"

__attribute__((section(".text.sfxcnv_MakeCftSrcBuf")))
void sfxcnv_MakeCftSrcBuf(SfxHn *sfx, SfxInf *src, SfxPlaneInf *inf)
{
    switch (src->kind) {
    case 1:
        inf->type = src->kind;
        inf->y_ptr = src->y_ptr;
        inf->y_width = src->width;
        inf->y_pitch = src->y_pitch;
        inf->y_height = src->y_height;
        break;
    case 2:
        inf->type = 1;
        inf->y_ptr = src->y_ptr;
        inf->y_width = src->width;
        inf->y_pitch = src->y_pitch;
        inf->y_height = src->y_height;
        break;
    case 3:
        inf->type = src->kind;
        inf->y_ptr = src->y_ptr;
        inf->y_width = src->width;
        inf->u_ptr = src->u_ptr;
        inf->y_pitch = src->y_pitch;
        inf->v_ptr = src->v_ptr;
        inf->y_height = src->y_height;
        inf->u_width = src->width / 2;
        inf->u_pitch = src->u_pitch;
        inf->u_height = src->u_height;
        inf->v_width = src->width / 2;
        inf->v_pitch = src->v_pitch;
        inf->v_height = src->v_height;
        break;
    default:
        SFXLIB_Error(sfx, src, D_00459F20);
        break;
    }
}
