/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"

/* compiler: cygnus-2.96 ; extra keys: none */
__attribute__((section(".text.MPV_CheckDelim")))
int MPV_CheckDelim(unsigned char *b) {
    int c;
    int r;

    c = b[0];
    c <<= 8;
    c |= b[1];
    c <<= 8;
    c |= b[2];
    c <<= 8;
    c |= b[3];
    if (c == 0x100) {
        r = MPV_DLM_PSC;
    } else if (c == 0x101) {
        r = MPV_DLM_SLICE;
    } else if ((unsigned int)(c - 0x102) < 0xAE) {
        r = MPV_DLM_SLICE_NEXT;
    } else if (c == 0x1B2) {
        r = MPV_DLM_UDSC;
    } else if (c == 0x1B3) {
        r = MPV_DLM_SHC;
    } else if (c == 0x1B5) {
        r = MPV_DLM_ESC;
    } else if (c == 0x1B7) {
        r = MPV_DLM_SEC;
    } else if ((c ^ 0x1B8) == 0) {
        r = MPV_DLM_GSC;
    } else {
        r = 0;
    }
    return r;
}

/* Finds the first start code (00 00 01 xx) in the len bytes at buf whose MPV_CheckDelim bits are in
 * mask. Returns its address, or 0 when there is none. */
__attribute__((section(".text.MPV_SearchDelim")))
Sint8 *MPV_SearchDelim(Sint8 *buf, int len, int mask)
{
    Sint8 *end = buf + len;
    /* unsigned: retail's switch has no test for a value below 0 (0x3693C0-0x3693D8) */
    unsigned int state = 0;
    Sint8 c;

    while (buf < end) {
        c = *buf++;
        switch (state) {
        case 0:
            if (c == 0)
                state = 1;
            break;
        case 1:
            state = (c == 0) ? 2 : 0;
            break;
        case 2:
            if (c == 1)
                state = 3;
            else if (c != 0)
                state = 0;
            break;
        case 3:
            /* (unsigned char *): MPV_CheckDelim reads the bytes unsigned */
            if (mask & MPV_CheckDelim((unsigned char *)(buf - 4)))
                return buf - 4;
            state = 0;
            break;
        }
    }
    return 0;
}
