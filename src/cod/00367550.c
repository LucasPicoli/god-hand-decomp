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

/* Parses an MPEG system header into obj->sysHd, collects P-STD buffer entries, and invokes obj->sysHdCb if registered. */
__attribute__((section(".text.mpsdec_DecSysHd")))
void mpsdec_DecSysHd(MpsDec *obj, unsigned char *buf, int *outLen)
{
    MpsSysHdCbInfo info;
    MpsSysHd *hdr = &obj->sysHd;
    char *ptr = (char *)(((unsigned int)buf + 4) & -4);
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int pktRateByte;
    unsigned char *end;

    bitpos = (((int)buf - (int)ptr) + 4) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);

    GET_BITS(hdr->headerLen, 16);
    SKIP_BITS(1);
    GET_BITS(hdr->rateBound, 22);
    SKIP_BITS(1);
    GET_BITS(hdr->audioBound, 6);
    GET_BIT1(hdr->fixedFlag);
    GET_BIT1(hdr->cspsFlag);
    GET_BIT1(hdr->sysAudioLock);
    GET_BIT1(hdr->sysVideoLock);
    SKIP_BITS(1);
    GET_BITS(hdr->videoBound, 5);
    GET_BITS(pktRateByte, 8);

    info.numEnt = 0;
    while ((cur >> 31) != 0) {
        unsigned int sid;
        unsigned int scale;
        unsigned int sz;

        GET_BITS(sid, 8);
        SKIP_BITS(2);
        GET_BIT1(scale);
        GET_BITS(sz, 13);
        info.ent[info.numEnt].streamId = sid;
        info.ent[info.numEnt].scale = scale;
        info.ent[info.numEnt].size = sz;
        info.numEnt++;
    }

    end = (unsigned char *)ptr + ((bitpos + 7) >> 3) - 8;
    *outLen = end - buf;
    if (MPS_CheckDelim(end) == 0 && MPS_CheckDelim(end + 1) == MPS_DELIM_PES) {
        (*outLen)++;
    }
    if (obj->sysHdCb != 0) {
        info.rateBound = hdr->rateBound;
        info.audioBound = hdr->audioBound;
        info.fixedFlag = hdr->fixedFlag;
        info.cspsFlag = hdr->cspsFlag;
        info.sysAudioLock = hdr->sysAudioLock;
        info.sysVideoLock = hdr->sysVideoLock;
        info.videoBound = hdr->videoBound;
        info.packetRateRestriction = pktRateByte >> 7;
        info.reserved = pktRateByte & 0x7F;
        obj->sysHdCb(obj->sysHdCbObj, &info);
    }
}
