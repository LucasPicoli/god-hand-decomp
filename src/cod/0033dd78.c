/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"
#include "godhand/newlibString.h"

/* Reads the RIFF/WAVE header: finds the "RIFF" and "data" tags, then fills in the format. */
__attribute__((section(".text.ADX_DecodeInfoWav")))
int ADX_DecodeInfoWav(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code, Sint8 *bps,
                      Sint8 *blklen, Sint8 *nch, Sint32 *sfreq, Sint32 *total_nsmpl,
                      Sint32 *blknsmpl, Sint16 *cdctype)
{
    WavFmtChunk *fmt;
    int size;
    int i;
    for (i = 0; i < ibuflen; i++)
        if (func_003A50B4(ibuf + i, D_003EADA0, 4) == 0)
            break;
    if (i == ibuflen)
        return -1;
    if (i & 3)
        return -1;
    fmt = (WavFmtChunk *)(ibuf + i + 8);
    if (fmt->format >= 2)
        return -1;
    for (i = 0; i < ibuflen; i++)
        if (func_003A50B4(ibuf + i, D_003EADA4, 4) == 0)
            break;
    if (i == ibuflen)
        return -1;
    *dlen = i + 8;
    size = *(int *)(ibuf + i + 4);
    *code = -1;
    *sfreq = fmt->rate;
    *nch = fmt->channels;
    *bps = fmt->bits;
    *blklen = fmt->align;
    *total_nsmpl = size / *blklen;
    *blknsmpl = 1;
    if (*bps == 16) {
        *cdctype = ADXB_CDC_PCM16;
    } else if (*bps == 8) {
        *cdctype = ADXB_CDC_PCM8;
    } else if (*bps == 4) {
        *blklen = *nch * 2;
        *blknsmpl = 4;
        *total_nsmpl = size / 2 / *nch;
        *bps = 16;
        *cdctype = ADXB_CDC_4BIT;
    }
    if (*bps == 0)
        return -1;
    if (*blklen == 0)
        return -1;
    if (*nch != 1 && *nch != 2)
        return -1;
    return *sfreq == 0 ? -1 : 0;
}
