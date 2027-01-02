/* cygnus-2.96 matched TU. */
/* Built without -freorder-blocks, as its neighbours are. */
#include "godhand/adxHdr.h"

/* ADX_DecodeInfoExLoop, 0x33EBD0: reads the loop block of an ADX header: the inserted sample
 * count, the loop count, the loop type and the start and end of the loop as a sample and a byte
 * offset. Returns 0; -1 when ibuflen is below the shortest header with a loop block or the copy
 * offset is below that minus 4; -2 without the magic or when the loop count isn't 1; a nonzero
 * result of ADX_DecodeInfoExVer is passed on. *nloop is 0 until the count is read. */
__attribute__((section(".text.ADX_DecodeInfoExLoop")))
Sint32 ADX_DecodeInfoExLoop(Sint8 *ibuf, Sint32 ibuflen, Sint32 *lp_ins_nsmpl, Sint16 *nloop,
                            Sint16 *lp_type, Sint32 *lp_spos, Sint32 *lp_sofst,
                            Sint32 *lp_epos, Sint32 *lp_eofst)
{
    Uint8 ver, rev;
    Sint32 ret, hdlen, pos, nsmpl, count;

    *nloop = 0;
    ret = ADX_DecodeInfoExVer(ibuf, ibuflen, &ver, &rev);
    if (ret != 0)
        return ret;
    hdlen = 0x30;
    if (ver == ADXHDR_VER4)
        hdlen = 0x3C;
    if (ibuflen < hdlen)
        return ADXHDR_ERR_SHORT;
    /* no fixed layout: the ADX header's fields, read at their offsets from the buffer */
    if (ADXHDR_U16(*(Uint16 *)(ibuf + 0)) != ADXHDR_MAGIC)
        return ADXHDR_ERR_FORMAT;
    /* cast: a signed 16-bit field */
    if (ADXHDR_S16(*(Sint16 *)(ibuf + 2)) < hdlen - 4)
        return ADXHDR_ERR_SHORT;
    pos = (ver != ADXHDR_VER4) ? ADXHDR_LOOP_V3 : ADXHDR_LOOP_V4;
    /* cast: a signed 16-bit field */
    nsmpl = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    pos += 2;
    /* held wider than 16 bits: retail stores it as it is (0x33ED04) and narrows a copy for the
     * test (0x33ECF0) */
    count = ADXHDR_SWAP16B(ibuf + pos);
    pos += 2;
    *lp_ins_nsmpl = nsmpl;
    *nloop = count;
    /* cast: the count is a signed 16-bit field */
    if ((Sint16)count != 1)
        return ADXHDR_ERR_FORMAT;
    pos += 2;
    /* cast: a signed 16-bit field */
    *lp_type = ADXHDR_S16(*(Sint16 *)(ibuf + pos));
    pos += 2;
    /* cast, here and below: a 32-bit field, read as one word */
    *lp_spos = ADXHDR_SWAP32(*(Sint32 *)(ibuf + pos));
    pos += 4;
    /* cast: as above */
    *lp_sofst = ADXHDR_SWAP32(*(Sint32 *)(ibuf + pos));
    pos += 4;
    /* cast: as above */
    *lp_epos = ADXHDR_SWAP32(*(Sint32 *)(ibuf + pos));
    pos += 4;
    /* cast: as above */
    *lp_eofst = ADXHDR_SWAP32(*(Sint32 *)(ibuf + pos));
    return 0;
}
