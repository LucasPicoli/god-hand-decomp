/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"

#define READ_BE32(dst, p) \
        (dst) = *(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++

#define GET_BITS32(dst) \
        if (bitpos != 0) { \
            (dst) = cur | (next >> (32 - bitpos)); \
            cur = next << bitpos; \
        } else { \
            (dst) = cur; \
            cur = next; \
        } \
        READ_BE32(next, ptr)

#define GET_BITS1(dst) \
        (dst) = cur >> 31; \
        if (bitpos == 31) { \
            cur = next; \
            bitpos = 0; \
            READ_BE32(next, ptr); \
        } else { \
            bitpos += 1; \
            cur <<= 1; \
        }

/* The short case steps bitpos before cur: cur first, 2 instructions differ. */
#define GET_BITS(dst, n) \
        if (bitpos >= 32 - (n)) { \
            bitpos -= 32 - (n); \
            if (bitpos != 0) { \
                cur |= next >> ((n) - bitpos); \
                (dst) = cur >> (32 - (n)); \
                cur = next << bitpos; \
            } else { \
                (dst) = cur >> (32 - (n)); \
                cur = next; \
            } \
            READ_BE32(next, ptr); \
        } else { \
            (dst) = cur >> (32 - (n)); \
            bitpos += (n); \
            cur <<= (n); \
        }

#define PEEK_BITS(dst, n) \
        (dst) = cur >> (32 - (n)); \
        if (bitpos > 32 - (n)) { \
            (dst) |= next >> (64 - (n) - bitpos); \
        }

#define SKIP_BITS(n) \
        bitpos += (n); \
        if (bitpos >= 32) { \
            bitpos -= 32; \
            cur = next << bitpos; \
            READ_BE32(next, ptr); \
        } else { \
            cur <<= (n); \
        }

/* Returns 1 if an MPEG-1 P-picture bitstream contains an empty P-slice followed
 * by a valid terminating delimiter. The delimiter walk: a picture start code
 * continues only when that picture's coding type is 3 (B), else 0; a sequence
 * header continues; a sequence end returns 1 when its 4 bytes lie in the
 * buffer; a GOP header returns 1 only with closed_gop set (byte 7, bit 0x40)
 * and within the buffer. */
__attribute__((section(".text.MPV_IsEmptyPpic")))
int MPV_IsEmptyPpic(char *buf, int bufLen, int mbWidth)
{
    char *ptr;
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int val;
    int mbRem;
    int vlc;
    int len;
    char *curPos;
    char *delim;
    int kind;

    ptr = (char *)((int)buf & -4);
    bitpos = (buf - ptr) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);

    GET_BITS32(val);
    if (val != 0x101) {
        return 0;
    }

    GET_BITS(val, 5);
    GET_BITS1(val);
    if (val != 0) {
        return 0;
    }
    GET_BITS1(val);
    if (val == 0) {
        return 0;
    }

    PEEK_BITS(val, 5);
    if (val != 7) {
        return 0;
    }
    SKIP_BITS(5);

    mbRem = mbWidth - 1;
    for (;;) {
        PEEK_BITS(val, 11);
        if (val == 8) {
            SKIP_BITS(11);
            mbRem -= 33;
            if (mbRem >= 34) {
                continue;
            }
        }
        break;
    }

    if ((unsigned int)(mbRem - 1) >= 33) {
        return 0;
    }

    vlc = D_0045A378[mbRem];
    len = vlc & 0xFF;
    GET_BITS(val, len);
    if (val != (vlc >> 8)) {
        return 0;
    }

    PEEK_BITS(val, 5);
    if (val != 7) {
        return 0;
    }
    SKIP_BITS(5);

    {
        int pos;
        curPos = ptr + ((bitpos + 7) >> 3) - 8;
        pos = curPos - buf;
        if (pos > bufLen) {
            return 0;
        }
        for (;;) {
            delim = (char *)MPV_SearchDelim((Sint8 *)curPos, bufLen - pos, MPV_DLM_PSC | MPV_DLM_GSC | MPV_DLM_SHC | MPV_DLM_SEC);
            if (delim == 0) {
                return 0;
            }
            kind = MPV_CheckDelim((unsigned char *)delim);
            if (kind & MPV_DLM_PSC) {
                /* Byte 6's top bit through the sign: (unsigned char)delim[6] >> 7, 2 instructions differ. */
                if ((((delim[5] & 3) << 1) | ((unsigned int)delim[6] >> 31)) != 3) {
                    return 0;
                }
                curPos = delim + 1;
                pos = (delim - buf) + 1;
                continue;
            }
            if (kind & MPV_DLM_SHC) {
                curPos = delim + 1;
                pos = (delim - buf) + 1;
                continue;
            }
            if (kind & MPV_DLM_SEC) {
                pos = (delim - buf) + 4;
                if (pos > bufLen) {
                    return 0;
                }
                break;
            }
            if ((kind & MPV_DLM_GSC) == 0) {
                return 0;
            }
            if ((delim[7] & 0x40) == 0) {
                return 0;
            }
            pos = (delim - buf) + 7;
            if (pos <= bufLen) {
                break;
            }
            return 0;
        }
        return 1;
    }
}
