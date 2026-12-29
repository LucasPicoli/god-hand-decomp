/* cygnus-2.96 matched TU. */
/* Built without -freorder-blocks: with it, 117 words of 135 differ. */
#include "godhand/adxHdr.h"

/* ADX_DecodeInfoAinf, 0x33EE30: reads the AINF chunk of an ADX header: its length, the 16-byte
 * sound id, the volume and two pan values. Returns 0; -1 when ibuflen is below the shortest
 * header with an AINF chunk or the copy offset is below that minus 4; -2 without the magic or the
 * AINF tag; a nonzero result of ADX_DecodeInfoExVer is passed on. *ainfLen is 0 until the tag
 * is found. The steps come in the order of 3s-decomp's adx_dcd.c; retail alone adds the 0x14-byte
 * loop block (0x33EF14, 0x33EF30). */
__attribute__((section(".text.ADX_DecodeInfoAinf"))) Sint32 ADX_DecodeInfoAinf(
    Sint8 *ibuf, Sint32 ibuflen, Sint32 *ainfLen, char *ainf, Sint16 *defOutVol, Sint16 *defPan)
{
    Uint8 ver, rev;
    Sint32 ret, hdlen, pos, id;
    Sint16 loop;

    *ainfLen = 0;
    ret = ADX_DecodeInfoExVer(ibuf, ibuflen, &ver, &rev);
    if (ret != 0)
        return ret;
    hdlen = ADXHDR_MIN_V3;
    if (ver == ADXHDR_VER4)
        hdlen = ADXHDR_MIN_V4;
    if (ibuflen < hdlen)
        return ADXHDR_ERR_SHORT;
    /* no fixed layout: the ADX header's fields, read at their offsets from the buffer */
    if (ADXHDR_U16(*(Uint16 *)(ibuf + 0)) != ADXHDR_MAGIC)
        return ADXHDR_ERR_FORMAT;
    if (ADXHDR_S16(*(Sint16 *)(ibuf + 2)) < hdlen - 4)
        return ADXHDR_ERR_SHORT;
    pos = (ver != ADXHDR_VER4) ? ADXHDR_LOOP_V3 : ADXHDR_LOOP_V4;
    pos += 2;
    loop = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    pos += 2;
    if (loop != 0)
        pos += ADXHDR_LOOP_SIZE;
    /* pos moves past the tag before the test */
    id = ADXHDR_GET32(ibuf + pos);
    pos += 4;
    if (id != ADXHDR_TAG_AINF)
        return ADXHDR_ERR_FORMAT;
    /* here and below, the cast is the field's type and picks the load */
    *ainfLen = ADXHDR_SWAP32(*(Sint32 *)(ibuf + pos));
    pos += 4;
    /* copied inline (no call in retail) */
    __builtin_memcpy(ainf, ibuf + pos, sizeof(AdxAinfId));
    pos += sizeof(AdxAinfId);
    /* cast: a signed 16-bit field */
    *defOutVol = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    pos += 4;
    /* cast: a signed 16-bit field */
    defPan[0] = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    pos += 2;
    /* cast: a signed 16-bit field */
    defPan[1] = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    return 0;
}
