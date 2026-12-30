/* include/godhand/cMessDrawFontCode.h - per-code glyph height of cMessDrawFont.
 *
 * func_002B0A58 and func_002B0BE0 are one body on the font's two metrics
 * (func_002A4B88 and func_002A4BA0). cMessDrawFont.unk34[1] (0x38) is the
 * ruby band height they add when flags & 1.
 */
#ifndef GODHAND_CMESSDRAWFONTCODE_H
#define GODHAND_CMESSDRAWFONTCODE_H

#include "godhand/cMessDrawFont.h"
#include "godhand/cFont.h"
#include "godhand/cMessage.h"

extern float func_002B0A58(cMessDrawFont *self, unsigned short *text, float *scale);
extern float func_002B0BE0(cMessDrawFont *self, unsigned short *text, float *scale);
extern int func_002A4B88(cFont *font, int code);
extern int func_002A4BA0(cFont *font, unsigned short code);
extern cMessage *D_003C23A4;    /* the message manager */
extern unsigned short *cMessage_getMessageAddr(cMessage *self, unsigned short id);
extern int cMessCommon_getCodeSize(unsigned int code);
extern int func_002A4B20(cFont *font, unsigned short code);

struct MessWin;
/* 1 if text reaches a control code of kind before its end, another 0x80xx
 * code or a wait code; self is not read. */
int func_002B45F8(struct MessWin *self, unsigned short *text, unsigned short kind);

#endif
