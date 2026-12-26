/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_GetOutBps")))
Sint32 ADXB_GetOutBps(ADX_BASIC *b)
{
    Sint32 mode;
    Sint32 x;

    mode = b->fmttype;
    if (mode == ADXB_FMT_ADX) {
        return 16;
    }
    if (mode == ADXB_FMT_SPSD) {
        x = b->cdctype;
        if (x == ADXB_CDC_4BIT) {
            return 4;
        }
        if (x == ADXB_CDC_PCM8) {
            return 8;
        }
        return 16;
    }
    if (mode == ADXB_FMT_WAV) {
        x = b->cdctype;
        if (x == ADXB_CDC_4BIT) {
            return 4;
        }
        return 16;
    }
    return 16;
}

__attribute__((section(".text.ADX_ScanInfoCode")))
Sint32 ADX_ScanInfoCode(Sint8 *buf, Sint32 size, Sint16 *out)
{
    Sint32 i;
    Sint32 pos;
    Sint32 code;

    pos = 0x7FFFFFFF;
    code = 128;
    size--;
    for (i = 0; i < size; i += 2) {
        if (*(Uint16 *)(buf + i) == code) {
            if (i < pos) {
                pos = i;
            }
            break;
        }
    }
    if (pos != 0x7FFFFFFF) {
        *out = pos;
        return 0;
    }
    *out = 0;
    return -1;
}
