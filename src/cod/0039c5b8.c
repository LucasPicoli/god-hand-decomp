/* ee-2.9-991111 matched TU. */
/* _getAllRefs: queue one macroblock's predictions through _getRef0. */
#include "godhand/sceMpeg.h"

/* Queues the forward prediction when the macroblock has one or the picture is a P picture, then the
 * backward one when it has that, with avg 1 if the forward block ran. A frame picture is predicted
 * from fwdFrame and bwdFrame, a field picture from the fields at fwdTop..bwdBot. A P macroblock
 * without MPEG_MB_FORWARD gets a single 16-line prediction whatever motionType is. A motionType a
 * path does not take is reported through _sceMpegError1; the backward frame-picture path takes any
 * value other than 2 as two field predictions. */
__attribute__((section(".text._getAllRefs")))
void _getAllRefs(MpegDec *dec, int bx, int by, int mbType, int motionType,
                 int PMV[2][2][2], int mvfs[2][2], int *dmvector)
{
    int DMV[2][2];
    int avg;
    /* In a frame picture, the field argument (1) of the field predictions; otherwise the
     * row of ref[] to read. Retail holds both in $s3: 1 at 0x39C5E8 and 0x39CAC0, 0 or 1 from
     * 0x39C864. Two variables: 450 for 449 instructions. Constants for the 1s: 447 for 449. */
    int sel;

    sel = 1;
    avg = 0;
    dec->mc[dec->mcSet].num = 0;
    if ((mbType & MPEG_MB_FORWARD) || dec->picture_coding_type == MPEG_P_TYPE) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            if (motionType == 2 || !(mbType & MPEG_MB_FORWARD)) {
                _getRef0(dec, dec->fwdFrame, 0, 0, 0, 16, bx, by,
                         PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motionType == 1) {
                _getRef0(dec, dec->fwdFrame, mvfs[0][0], 0, 0, 8, bx, by,
                         PMV[0][0][0], PMV[0][0][1] >> 1, sel, 0);
                _getRef0(dec, dec->fwdFrame, mvfs[1][0], 1, 0, 8, bx, by,
                         PMV[1][0][0], PMV[1][0][1] >> 1, sel, 0);
            } else if (motionType == 3) {
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(dec, dec->fwdFrame, 0, 0, 0, 8, bx, by,
                         PMV[0][0][0], PMV[0][0][1] >> 1, sel, 0);
                _getRef0(dec, dec->fwdFrame, 1, 0, 0, 8, bx, by,
                         DMV[0][0], DMV[0][1], sel, 1);
                _getRef0(dec, dec->fwdFrame, 1, 1, 0, 8, bx, by,
                         PMV[0][0][0], PMV[0][0][1] >> 1, sel, 0);
                _getRef0(dec, dec->fwdFrame, 0, 1, 0, 8, bx, by,
                         DMV[1][0], DMV[1][1], sel, 1);
            } else {
                _sceMpegError1(dec, D_0045E640, motionType);
            }
        } else {
            int field = dec->picture_structure == MPEG_BOTTOM_FIELD;
            MpegPic *ref[2][2];

            ref[0][0] = dec->fwdTop;
            ref[0][1] = dec->fwdBot;
            ref[1][0] = dec->bwdTop;
            ref[1][1] = dec->bwdBot;
            /* if/else, here and twice below: `sel = 0; if` at all three, 7 words differ (of 449);
             * assigning the condition to sel, 448 for 449 instructions */
            if (dec->picture_coding_type == MPEG_P_TYPE && dec->secondField != 0
                && field != mvfs[0][0])
                sel = 1;
            else
                sel = 0;
            if (motionType == 1 || !(mbType & MPEG_MB_FORWARD)) {
                _getRef0(dec, ref[sel][mvfs[0][0]], 0, 0, 0, 16, bx, by,
                         PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motionType == 2) {
                _getRef0(dec, ref[sel][mvfs[0][0]], 0, 0, 0, 8, bx, by,
                         PMV[0][0][0], PMV[0][0][1], 0, 0);
                if (dec->picture_coding_type == MPEG_P_TYPE && dec->secondField != 0
                    && field != mvfs[1][0])
                    sel = 1;
                else
                    sel = 0;
                _getRef0(dec, ref[sel][mvfs[1][0]], 0, 0, 8, 8, bx, by,
                         PMV[1][0][0], PMV[1][0][1], 0, 0);
            } else if (motionType == 3) {
                if (dec->secondField != 0)
                    sel = 1;
                else
                    sel = 0;
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(dec, ref[0][field], 0, 0, 0, 16, bx, by,
                         PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(dec, ref[sel][!field], 0, 0, 0, 16, bx, by,
                         DMV[0][0], DMV[0][1], 0, 1);
            } else {
                _sceMpegError1(dec, D_0045E660, motionType);
            }
        }
        avg = 1;
    }
    if (mbType & MPEG_MB_BACKWARD) {
        if (dec->picture_structure == MPEG_FRAME_PICTURE) {
            /* _getRef0's field argument, set at 0x39CAC0; constants instead: 448 for 449 */
            int field = 1;

            if (motionType == 2) {
                _getRef0(dec, dec->bwdFrame, 0, 0, 0, 16, bx, by,
                         PMV[0][1][0], PMV[0][1][1], 0, avg);
            } else {
                _getRef0(dec, dec->bwdFrame, mvfs[0][1], 0, 0, 8, bx, by,
                         PMV[0][1][0], PMV[0][1][1] >> 1, field, avg);
                _getRef0(dec, dec->bwdFrame, mvfs[1][1], 1, 0, 8, bx, by,
                         PMV[1][1][0], PMV[1][1][1] >> 1, field, avg);
            }
        } else if (motionType == 1) {
            _getRef0(dec, mvfs[0][1] ? dec->bwdBot : dec->bwdTop,
                     0, 0, 0, 16, bx, by, PMV[0][1][0], PMV[0][1][1], 0, avg);
        } else if (motionType == 2) {
            _getRef0(dec, mvfs[0][1] ? dec->bwdBot : dec->bwdTop,
                     0, 0, 0, 8, bx, by, PMV[0][1][0], PMV[0][1][1], 0, avg);
            _getRef0(dec, mvfs[1][1] ? dec->bwdBot : dec->bwdTop,
                     0, 0, 8, 8, bx, by, PMV[1][1][0], PMV[1][1][1], 0, avg);
        } else {
            _sceMpegError1(dec, D_0045E680, motionType);
        }
    }
}
