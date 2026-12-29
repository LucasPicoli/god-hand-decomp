/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _updateRefImage */

__attribute__((section(".text._updateRefImage")))
int _updateRefImage(MpegDec *c, int p2)
{
    MpegPic *p;
    MpegPic *t;
    MpegPic *sel;
    int n;
    int ret;

    p = 0;
    ret = 0;
    n = (c->picture_structure == MPEG_FRAME_PICTURE) ? 2 : 4;
    if (c->picture_coding_type == MPEG_B_TYPE) {
        c->curFrame = c->auxFrame;
        c->curTop = c->auxTop;
        c->curBot = c->auxBot;
        if (c->numI + c->numP >= n) {
            c->unk0FC = 0;
            c->broken_link = 0;
            c->closed_gop = 0;
        }
        if ((c->unk0FC != 0 || c->broken_link != 0) && c->closed_gop == 0) {
            c->fwdFrame->decoded = 0;
            c->fwdTop->decoded = 0;
            c->fwdBot->decoded = 0;
        }
        c->unk0FC = 0;
        c->broken_link = 0;
        if (c->picture_structure == MPEG_FRAME_PICTURE) {
            if (c->fwdFrame->decoded == 1 || c->closed_gop != 0) {
                if (c->bwdFrame->decoded == 1)
                    ret = 1;
            }
        } else {
            if (((c->fwdTop->decoded == 1 && c->fwdBot->decoded == 1) || c->closed_gop != 0)
                && c->bwdTop->decoded == 1) {
                if (c->bwdBot->decoded == 1)
                    ret = 1;
            }
        }
    } else {
        if (p2 == 0) {
            t = c->fwdFrame; c->fwdFrame = c->bwdFrame; c->bwdFrame = t;
            t = c->fwdTop; c->fwdTop = c->bwdTop; c->bwdTop = t;
            t = c->fwdBot; c->fwdBot = c->bwdBot; c->bwdBot = t;
        }
        c->curFrame = c->bwdFrame;
        c->curTop = c->bwdTop;
        c->curBot = c->bwdBot;
        if (c->picture_structure == MPEG_FRAME_PICTURE) {
            if (c->picture_coding_type != MPEG_P_TYPE || c->fwdFrame->decoded == 1)
                ret = 1;
        } else {
            sel = (c->picture_structure == MPEG_TOP_FIELD) ? c->bwdBot : c->bwdTop;
            if (c->picture_coding_type != MPEG_P_TYPE
                || (p2 != 0 && sel->decoded == 1)
                || (c->fwdTop->decoded == 1 && c->fwdBot->decoded == 1))
                ret = 1;
        }
    }
    switch (c->picture_structure) {
    case MPEG_FRAME_PICTURE: p = c->curFrame; break;
    case MPEG_TOP_FIELD: p = c->curTop; break;
    case MPEG_BOTTOM_FIELD: p = c->curBot; break;
    }
    p->decoded = 0;
    p->pts = c->pts;
    p->picture_coding_type = c->picture_coding_type;
    p->dts = c->dts;
    p->picture_structure = c->picture_structure;
    p->progressive_sequence = c->progressive_sequence;
    p->progressive_frame = c->progressive_frame;
    p->top_field_first = c->top_field_first;
    p->repeat_first_field = c->repeat_first_field;
    p->frame_centre_horizontal_offset[0] = c->frame_centre_horizontal_offset[0];
    p->frame_centre_horizontal_offset[1] = c->frame_centre_horizontal_offset[1];
    p->frame_centre_horizontal_offset[2] = c->frame_centre_horizontal_offset[2];
    p->frame_centre_vertical_offset[0] = c->frame_centre_vertical_offset[0];
    p->frame_centre_vertical_offset[1] = c->frame_centre_vertical_offset[1];
    p->frame_centre_vertical_offset[2] = c->frame_centre_vertical_offset[2];
    p->display_horizontal_size = c->display_horizontal_size;
    p->display_vertical_size = c->display_vertical_size;
    return ret;
}
