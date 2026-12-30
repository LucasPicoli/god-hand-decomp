/* include/godhand/sfbufCnt.h - calls on Sofdec's track buffers (CRI libsfd, src/cod/0034c*.c). The
 * buffers themselves are SfdTrack.buf, and SupInfo what each is supplied with (Sfd.h).
 */
#ifndef GODHAND_SFBUFCNT_H
#define GODHAND_SFBUFCNT_H

#include "godhand/Sfd.h"

#define SFBUF_ERR_SUPPLY   0xFF00040B

extern int Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(void *obj, int mode, int len);
extern void sfbuf_ResetConti(void *buf);
struct SftimHn;
/* Track ch's waiting data, in span. */
extern int SFBUF_RingGetRead(struct SftimHn *hn, int ch, SfdRbSpan *span);
/* Read and set track ch's continuity record: the last delimiter and end searched for. */
extern void SFBUF_RingGetDlm(struct SftimHn *hn, int ch, char **pos, char **end);
extern void SFBUF_RingSetDlm(struct SftimHn *hn, int ch, char *pos, char *end);
/* -1 when q has no SJ object; with f0 == 0, also -1 when buf is 0, size is not positive or f14 is
 * positive. Otherwise 0. */
extern int sfbuf_ChkSupSj(SupInfo *q);
/* Set up track q->idx of hn from q; 0, or an error code. */
extern int SFBUF_SetSupplySj(void *hn, SupInfo *q);

#endif
