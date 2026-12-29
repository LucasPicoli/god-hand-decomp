/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

__attribute__((section(".text._sceMpegSliceA0")))
int _sceMpegSliceA0(MpegDec *s, int unused, int *p3, int *p4, int PMV[2][2][2])
{
    int code;
    int mb;

    s->fault = 0;
    flushByteBoundary(s);
    while (_sceMpegPeepBit(s, 24) != 1) {
        if (s->abort != 0)
            break;
        func_003A0E20(s, 8);
    }
    code = _sceMpegPeepBit(s, 32);
    if (code < 0x101 || code > 0x1AF) {
        _sceMpegError1(s, D_0045E7A8, code);
        return 2;
    }
    func_003A0F80(s);
    s->quantiser_scale_code = _sceMpegNextBit(s, 5);
    if (_sceMpegNextBit(s, 1) != 0) {
        _sceMpegNextBit(s, 1);
        func_003A0E20(s, 7);
        while (_sceMpegNextBit(s, 1) != 0)
            func_003A0E20(s, 8);
    }
    mb = _sceMpegMbAddressIncrement(s);
    *p4 = mb;
    if (s->fault != 0) {
        _sceMpegError(s, D_0045E7D0);
        return 1;
    }
    *p3 = ((code & 0xFF) - 1) * s->mb_width + mb - 1;
    *p4 = 1;
    s->dcReset = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;
    return 0;
}
