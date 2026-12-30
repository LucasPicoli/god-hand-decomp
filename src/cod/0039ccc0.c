/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"
#include "godhand/eeRegs.h"

__attribute__((section(".text._motionComp0")))
int _motionComp0(MpegDec *dec, int mba, int ninc, int mbType, int motionType, int PMV[2][2][2],
                 int mvfs[2][2], int *dmvector)
{
    int intra = mbType & 1;
    int x = mba % dec->mb_width;
    int y = mba / dec->mb_width;
    int bx = x * 16;
    int by = y * 16;
    MpegPic *pic;

    if (intra) {
        while ((D9_CHCR >> 8) & 1)
            ;
        dec->mc[dec->mcSet].predict = 0;
    } else {
        if (motionType < 1 || motionType > 3) {
            _sceMpegError1(dec, D_0045E6A0, motionType);
            dec->fault = 1;
            return 0;
        }
        _getAllRefs(dec, bx, by, mbType, motionType, PMV, mvfs, dmvector);
        while ((D9_CHCR >> 8) & 1)
            ;
        dmaRefImage(dec);
        dec->mc[dec->mcSet].predict = 1;
    }
    if (ninc == 1 && (mbType & 2))
        dec->mc[dec->mcSet].unk134 = 1;
    else
        dec->mc[dec->mcSet].unk134 = 0;
    dec->mc[dec->mcSet].intra = intra;
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        /* casts: a picture's data is an address held as an int */
        dec->mc[dec->mcSet].dst = (void *)(dec->curFrame->data
                                           + (x * dec->curFrame->mbHeight + y) * 0x180);
    } else {
        if (dec->picture_structure == MPEG_BOTTOM_FIELD)
            pic = dec->curBot;
        else
            pic = dec->curTop;
        /* cast: as above */
        dec->mc[dec->mcSet].dst = (void *)(pic->data + (x * pic->mbHeight + y) * 0x180);
    }
    return 1;
}
