/* cygnus-2.96 matched TU. */

#include "godhand/MpsDec.h"

#define READ_BE32(dst, p) \
        (dst) = *(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++; \
        (dst) <<= 8; \
        (dst) |= (unsigned char)*(p)++

/* A 2-bit read: with bitpos below 32, a read that runs into next takes
 * exactly one bit of it, so the shifts are constants. GET_BITS(ver, 2)
 * instead: 283 vs 281 words, 232 differ. */
#define GET_BITS2(dst) \
        if (bitpos >= 30) { \
            bitpos -= 30; \
            if (bitpos != 0) { \
                cur |= next >> 1; \
                (dst) = cur >> 30; \
                cur = next << 1; \
            } else { \
                (dst) = cur >> 30; \
                cur = next; \
            } \
            READ_BE32(next, ptr); \
        } else { \
            (dst) = cur >> 30; \
            cur <<= 2; \
            bitpos += 2; \
        }

#define GET_BITS(dst, n) \
        if (bitpos >= (32 - (n))) { \
            bitpos -= (32 - (n)); \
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
            cur <<= (n); \
            bitpos += (n); \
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

/* Parses an MPEG-1 pack header from buf into obj->pack (SCR, version flag, mux rate) and writes 12 to *outLen. */
__attribute__((section(".text.mpsdec_DecPackHd")))
void mpsdec_DecPackHd(MpsDec *obj, unsigned char *buf, int *outLen)
{
    MpsPackHd *pack = &obj->pack;
    char *ptr = (char *)(((unsigned int)buf + 4) & -4);
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int ver;
    unsigned int scrHi;
    unsigned int scrMid;
    unsigned int scrLo;
    unsigned int muxRate;

    bitpos = (((int)buf - (int)ptr) + 4) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);

    GET_BITS2(ver);
    SKIP_BITS(2);
    GET_BITS(scrHi, 3);
    SKIP_BITS(1);
    GET_BITS(scrMid, 15);
    SKIP_BITS(1);
    GET_BITS(scrLo, 15);
    SKIP_BITS(1);
    SKIP_BITS(1);
    GET_BITS(muxRate, 22);

    pack->scr = ((long)scrHi << 30) | ((long)scrMid << 15) | (long)scrLo;
    pack->isMpeg1 = (ver == 0);
    pack->muxRate = muxRate;
    *outLen = 12;
}
