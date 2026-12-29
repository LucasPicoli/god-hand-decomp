/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

typedef struct ExtTbl {
    void (*f[11])(MpegDec *s);
} ExtTbl;

extern const ExtTbl D_0045E968;

__attribute__((section(".text._extensionAndUserData")))
void _extensionAndUserData(MpegDec *s)
{
    ExtTbl tbl = D_0045E968;
    int code;
    int id;

    flushByteBoundary(s);
    while (_sceMpegPeepBit(s, 24) != 1) {
        if (s->abort != 0)
            break;
        func_003A0E20(s, 8);
    }
    while ((code = _sceMpegPeepBit(s, 32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            func_003A0F80(s);
            id = _sceMpegNextBit(s, 4);
            id = ((unsigned int)id > 10U) ? 0 : id;
            tbl.f[id](s);
            flushByteBoundary(s);
            while (_sceMpegPeepBit(s, 24) != 1) {
                if (s->abort != 0)
                    break;
                func_003A0E20(s, 8);
            }
        } else {
            func_003A0F80(s);
            flushByteBoundary(s);
            while (_sceMpegPeepBit(s, 24) != 1) {
                if (s->abort != 0)
                    break;
                func_003A0E20(s, 8);
            }
        }
    }
}
