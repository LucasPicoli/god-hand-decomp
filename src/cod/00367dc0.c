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

#define GET_BITS32(dst) \
    if (bitpos != 0) { \
        (dst) = cur | (next >> (32 - bitpos)); \
        cur = next << bitpos; \
    } else { \
        (dst) = cur; \
        cur = next; \
    } \
    READ_BE32(next, ptr)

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

#define GET_BIT1(dst) \
    (dst) = cur >> 31; \
    if (bitpos == 31) { \
        cur = next; \
        bitpos = 0; \
        READ_BE32(next, ptr); \
    } else { \
        bitpos++; \
        cur <<= 1; \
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

#define PEEK_BITS(dst, n) \
    (dst) = cur >> (32 - (n)); \
    if (bitpos > (32 - (n))) { \
        (dst) |= next >> (64 - (n) - bitpos); \
    }

/* Parses an MPEG-1 packet header (stream ID, packet length, optional STD buffer size and PTS/DTS) into obj->pkt. */
__attribute__((section(".text.mpsdec_DecPketHd")))
void mpsdec_DecPketHd(MpsDec *obj, unsigned char *buf, int *outHdrLen, int lenBytes)
{
    MpsPktHd *pkt = &obj->pkt;
    char *ptr = (char *)(((unsigned int)buf + 3) & -4);
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int sid;
    int streamType;
    int streamSub;
    int hdrBase;
    unsigned int bits;
    unsigned int tsHi;
    unsigned int tsMid;
    unsigned int tsLo;
    int hdrLen;
    unsigned char *end;

    bitpos = (((int)buf - (int)ptr) + 3) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);

    GET_BITS(sid, 8);
    pkt->streamId = sid;
    if (sid - 0xE0 < 0x10) {
        streamType = 1;
        streamSub = sid - 0xE0;
    } else if (sid - 0xC0 < 0x20) {
        streamType = 0;
        streamSub = sid - 0xC0;
    } else if (sid == 0xBD) {
        streamType = 2;
        streamSub = 1;
    } else if (sid == 0xBF) {
        streamType = 2;
        streamSub = 2;
    } else if (sid == 0xBE) {
        streamType = 3;
        streamSub = 0;
    } else {
        streamType = 4;
        streamSub = 0;
    }
    pkt->streamType = streamType;
    pkt->streamSub = streamSub;

    if (lenBytes == 2) {
        GET_BITS(pkt->pktLen, 16);
        hdrBase = 6;
    } else {
        GET_BITS32(pkt->pktLen);
        hdrBase = 8;
    }

    if (sid - 0xBE < 2) {
        *outHdrLen = hdrBase;
        pkt->payloadLen = pkt->pktLen;
        return;
    }

    for (;;) {
        PEEK_BITS(bits, 8);
        if (bits != 0xFF) {
            break;
        }
        SKIP_BITS(8);
    }

    PEEK_BITS(bits, 2);
    if (bits == 1) {
        unsigned int scale;
        unsigned int sz;

        SKIP_BITS(2);
        GET_BIT1(scale);
        GET_BITS(sz, 13);
        sz <<= 7;
        if (scale != 0) {
            sz <<= 3;
        }
        pkt->stdBufSize = sz;
    }

    PEEK_BITS(bits, 4);
    if (bits == 2) {
        SKIP_BITS(4);
        GET_BITS(tsHi, 3);
        SKIP_BITS(1);
        GET_BITS(tsMid, 15);
        SKIP_BITS(1);
        GET_BITS(tsLo, 15);
        SKIP_BITS(1);
        pkt->dts = -1;
        pkt->pts = ((long)tsHi << 30) | ((long)tsMid << 15) | (long)tsLo;
    } else if (bits == 3) {
        SKIP_BITS(4);
        GET_BITS(tsHi, 3);
        SKIP_BITS(1);
        GET_BITS(tsMid, 15);
        SKIP_BITS(1);
        GET_BITS(tsLo, 15);
        SKIP_BITS(1);
        pkt->pts = ((long)tsHi << 30) | ((long)tsMid << 15) | (long)tsLo;
        SKIP_BITS(4);
        GET_BITS(tsHi, 3);
        SKIP_BITS(1);
        GET_BITS(tsMid, 15);
        SKIP_BITS(1);
        GET_BITS(tsLo, 15);
        SKIP_BITS(1);
        pkt->dts = ((long)tsHi << 30) | ((long)tsMid << 15) | (long)tsLo;
    } else {
        SKIP_BITS(8);
        pkt->pts = -1;
        pkt->dts = -1;
    }

    end = (unsigned char *)ptr + ((bitpos + 7) >> 3) - 8;
    hdrLen = end - buf;
    *outHdrLen = hdrLen;
    pkt->payloadLen = pkt->pktLen + hdrBase - hdrLen;
}
