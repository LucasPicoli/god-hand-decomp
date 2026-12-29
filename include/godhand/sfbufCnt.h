/* include/godhand/sfbufCnt.h - calls on Sofdec's track buffers (CRI libsfd, src/cod/0034c*.c). The
 * buffers themselves are SfdTrack.buf, and SupInfo what each is supplied with (Sfd.h).
 */
#ifndef GODHAND_SFBUFCNT_H
#define GODHAND_SFBUFCNT_H

#include "godhand/Sfd.h"

#define SFBUF_ERR_SUPPLY   0xFF00040B

extern int Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(void *obj, int mode, int len);
extern void sfbuf_ResetConti(void *buf);
/* -1 when q has no SJ object; with f0 == 0, also -1 when buf is 0, size is not positive or f14 is
 * positive. Otherwise 0. */
extern int sfbuf_ChkSupSj(SupInfo *q);

#endif
