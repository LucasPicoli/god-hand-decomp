/* include/godhand/sfbufCnt.h - calls on Sofdec's track buffers (CRI libsfd, src/cod/0034c*.c). The
 * buffers themselves are SfdTrack.buf, and SupInfo what each is supplied with (Sfd.h).
 */
#ifndef GODHAND_SFBUFCNT_H
#define GODHAND_SFBUFCNT_H

#include "godhand/Sfd.h"

#define SFBUF_ERR_SUPPLY   0xFF00040B

extern int Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(void *obj, int mode, int len);
extern void sfbuf_ResetConti(void *buf);
/* A new ring buffer joint over size bytes of buf, with extra bytes after them, or 0. */
extern SjObj *func_003395A0(void *buf, int size, int extra);
/* The data sj has in lane, in ck1, and after a wrap in ck2, left where it is; its length. */
extern Sint32 sfbuf_PeekChunk(SjObj *sj, Sint32 lane, SjChunk *ck1, SjChunk *ck2);
struct SftimHn;
/* Track ch's waiting data, in span. */
extern int SFBUF_RingGetRead(struct SftimHn *hn, int ch, SfdRbSpan *span);
/* Read and set track ch's continuity record: the last delimiter and end searched for. */
extern void SFBUF_RingGetDlm(struct SftimHn *hn, int ch, Sint8 **pos, Sint8 **end);
extern void SFBUF_RingSetDlm(struct SftimHn *hn, int ch, Sint8 *pos, Sint8 *end);
/* -1 when q has no SJ object; with f0 == 0, also -1 when buf is 0, size is not positive or f14 is
 * positive. Otherwise 0. */
extern int sfbuf_ChkSupSj(SupInfo *q);
/* Set up track q->idx of hn from q; 0, or an error code. */
extern int SFBUF_SetSupplySj(void *hn, SupInfo *q);

#endif
