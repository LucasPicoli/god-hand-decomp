/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

extern void func_003B1F28(char *fmt, ...);

/* ee-2.9-991111 matched TU. */

__attribute__((section(".text._getpic")))
int _getpic(sceMpeg *mp)
{
    MpegDec *dec;
    int s2;
    int s3;

    s3 = 0;
    s2 = 1;
    dec = mp->sys;
    dec->seqEnd = 0;
    if ((dec->outBuf & 0x3F) != 0) {
        _sceMpegError1(dec, D_0045E490, dec->outBuf);
        return -1;
    }
    if (dec->abort != 0) {
        func_003B1F28(D_0045E4D0);
        return -1;
    }
    dec->shown = 0;
    do {
        if (s3 != -1) {
            do {
                s2 = _sceMpegNextHeader(dec);
                if (s2 < 0) return -1;
                if (s2 == 0) break;
                if (dec->picture_structure == dec->first_picture_structure) break;
            } while (dec->is_mpeg2 != 0);
        }
        switch (s2) {
        case 0:
            _sceMpegFlush(mp);
            dec->seqEnd = 1;
            break;
        case MPEG_I_TYPE:
            dec->numB = 0;
            dec->numP = 0;
            dec->numI = 0;
            s3 = _decodeOrSkip(mp, 0, dec->limitI);
            dec->numI = dec->numI + 1;
            break;
        case MPEG_P_TYPE:
            s3 = _decodeOrSkip(mp, dec->numP, dec->limitP);
            dec->numP = dec->numP + 1;
            break;
        case MPEG_B_TYPE:
        case 4:
            s3 = _decodeOrSkip(mp, dec->numB, dec->limitB);
            dec->numB = dec->numB + 1;
            break;
        }
        if (dec->abort != 0) {
            func_003B1F28(D_0045E510);
            return -1;
        }
        if (dec->shown != 0) return 1;
    } while (dec->seqEnd == 0);
    return 1;
}
