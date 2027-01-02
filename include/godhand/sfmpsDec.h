/* include/godhand/sfmpsDec.h - the steps of the Sofdec handle's system stream stage (sfmps_*), as
 * sfmps_DecodeOneUnit calls them. Each comment names the file with the definition. */
#ifndef GODHAND_SFMPSDEC_H
#define GODHAND_SFMPSDEC_H

#include "godhand/MpsDec.h"
#include "godhand/sftim.h"

/* Decode the unit at buf: len bytes up to the end of the ring buffer, room with those at its start.
 * *used: the bytes to take out. *skip: those of them that count as passed over (0034e4b0.c). */
int sfmps_DecodeOneUnit(SftimHn *hn, unsigned char *buf, int len, int *used, int *skip, int room);
/* 1 when there is enough at buf to decode; ends the stage at an end code (0034f4c0.c). */
int sfmps_ChkSupply(SftimHn *w, unsigned char *buf, int len, int len2);
/* What MPS_SetPesFn is given: passes the packet on to the handle's condition 0x5B (0034e790.c). */
void sfmps_pesfn(void *a0, int a1, long long a2);
/* Keep the start of a system header for the handle's header info (0034fc28.c). */
void sfmps_SetMpsRaw(SftimHn *hn, MpsDec *mps, const unsigned char *buf, int len);
/* Count one more stream joined on (0031f218.c). */
void sfmps_Concat(SftimHn *hn);
/* *out: the bytes from p to the next start code (0034e808.c). */
void sfmps_SkipNext(SftimHn *mps, const unsigned char *p, int len, int *out);
/* When the input track has ended, end the output tracks. *out, if given: whether it has
 * (00323478.c). */
void sfmps_ShortSupply(SftimHn *hn, int *out);
/* Copy the packet whose data is at dst to its stream's track. *outLen: its bytes. *outStatus: 1
 * once copied (00327d48.c). */
int sfmps_CopyPketData(SftimHn *hn, unsigned char *dst, int max, int *outLen, int *outStatus);

/* The stream's next chunk: *ptr, its *len bytes, and whether it is the last in *end
 * (0034e3a0.c). */
int sfmps_RingGetRead(SftimHn *hn, char **ptr, int *len, int unused, int *end);
/* Take n bytes out of the stream (00347310.c). */
int sfmps_RingAddRead(SftimHn *hn, int n);
/* Update the stream's flow count (003492a0.c). */
void sfmps_UpdateFlowCnt(SftimHn *hn);

#endif /* GODHAND_SFMPSDEC_H */
