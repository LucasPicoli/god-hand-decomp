/* include/godhand/cCockMess.h - cCockMess, a cockpit message display.
 *
 * The class name is retail's: func_0013F118 (slot 0x14) and
 * cCockMess_refillEntries (slot 0x1C) sit in the method table at 0x41E138,
 * right before the "9cCockMess" type string (0x41E170), as
 * cCockBossBar_roomInit (0x13C818) sits in the table right before
 * "12cCockBossBar". The field names are ours; offsets are exact.
 */
#ifndef GODHAND_CCOCKMESS_H
#define GODHAND_CCOCKMESS_H

#include "godhand/cIDBase.h"

#define COCKMESS_ENT_NUM    3           /* display entries 0..2 */
#define COCKMESS_MESS_NONE  0xFFFF      /* messNo with no message set */

typedef struct cCockMess {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x90 - sizeof(cIDBaseObj)];
    cIDBaseEnt *ent[COCKMESS_ENT_NUM];  /* 0x90 */
    /* cCockMess_SetMessNo (0x13F238) stores a number only while this is
     * COCKMESS_MESS_NONE. */
    int messNo;                         /* 0x9C */
} cCockMess;                            /* 0xA0: func_00141678 builds it at DispMgr+0x1520 and the
                                         * next display at +0x15C0 (0x141758, 0x141768) */

typedef char cCockMess_ent_check[((int)&((cCockMess *)0)->ent == 0x90) ? 1 : -1];
typedef char cCockMess_messNo_check[((int)&((cCockMess *)0)->messNo == 0x9C) ? 1 : -1];
typedef char cCockMess_size_check[(sizeof(cCockMess) == 0xA0) ? 1 : -1];

/* Load the display (id resource 1, item 0x11), then set messNo to
 * COCKMESS_MESS_NONE. Slot 0x14 of the method table at 0x41E138. */
void func_0013F118(cCockMess *self);

/* Restart the animation, mark the display playing and fill ent[0..2] from
 * cIDBase_getIDWork. Slot 0x1C of the method table at 0x41E138. */
void cCockMess_refillEntries(cCockMess *self);

/* Set the message number, the first entry's position and the third entry's base alpha;
 * nothing while a number is already set. */
void cCockMess_SetMessNo(cCockMess *self, unsigned short no, unsigned char a2, float x, float y);

/* Give the first two entries the message number at 0x9C, unless it is COCKMESS_MESS_NONE, then
 * move the display (0013f070.c). */
void UpdateLinkedFieldsAndMove_13F1C0(void *self);
/* Draw the display unless the word at 0x9C is COCKMESS_MESS_NONE (0013f208.c). */
void ForwardIdBaseTransIfValid_13F208(void *self);

#endif
