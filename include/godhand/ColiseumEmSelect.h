/* include/godhand/ColiseumEmSelect.h - ColiseumEmSelect, the coliseum enemy pick screen.
 *
 * The screen is a large object (more than 0x37E0 bytes). The fields below
 * are the ones the recovered methods touch; the rest stays unkNNN.
 * idBase at 0x60 is the display (ColiseumEmDisp.h); func_001F46E0 releases
 * the cIDBase at display+0x10 (it passes a0 + 0x10 to cIDBase_release,
 * 0x1F46EC). cardNode at 0x37D8 is a heap node owned by the screen; the
 * node's word at -0x20 is its heap. Offsets are exact.
 */
#ifndef GODHAND_COLISEUMEMSELECT_H
#define GODHAND_COLISEUMEMSELECT_H

#include "godhand/ColiseumBattle.h"

#define COLISEUMEM_ELEM_NUM 0x6F    /* CustomIDWork elements of the display */

/* The display at idBase (0x60); its layout is in ColiseumEmDisp.h. */
typedef struct ColiseumEmDisp ColiseumEmDisp;

typedef struct ColiseumEmSelect {
    char unk000[0x04];
    int vtIndex;                /* 0x04 index into the D_003BF0A8 dispatch table */
    int step;                   /* 0x08 position inside the current state */
    int unk0C;                  /* 0x0C */
    char unk010[0x54 - 0x10];
    int unk54;                  /* 0x54 cleared by ColiseumEmSelect__Initialize */
    char unk058[0x60 - 0x58];
    char idBase[0x10];          /* 0x60 sub-object released at close */
    char unk70[0x37A8 - 0x70];
    ColiseumRing ring;          /* 0x37A8 the ring under the cursor (0x1F4268) */
    short cursor;               /* 0x37D0 row of D_003BE8B0 the cursor is on */
    short slot;                 /* 0x37D2 its place among the seven shown */
    short top;                  /* 0x37D4 row shown first */
    short num;                  /* 0x37D6 rows there are to pick from */
    int *cardNode;              /* 0x37D8 heap node, 0 when none */
} ColiseumEmSelect;

/* The rings there are to pick from. */
extern ColiseumRing D_003BE8B0[];

/* Nonzero when the ring can be picked. ringNo is compared unnarrowed (0x1F4580, 0x1F459C); stage
 * is narrowed to 16 bits where it is used (0x1F45B4). */
int func_001F4530(ColiseumEmSelect *self, int ringNo, int stage);
/* Show the rules of the ring under the cursor on the status panel. arg1 isn't read. */
void func_001F4248(ColiseumEmSelect *self, int arg1);

/* Methods of the display at idBase (0x60); each takes the display. */
/* Release, move (after running the elements) or draw the ID base. */
void func_001F46E0(void *a0);
void func_001F4700(ColiseumEmDisp *self);
void func_001F4758(void *a0);
/* Show (on != 0) or hide element id, or every element when id is COLISEUMEM_ELEM_NUM. */
void SetCustomIDDispOneOrAll_1F4778(ColiseumEmDisp *self, int id, int on);
/* Hide the gauge block 0x50..0x60, then show it again when on != 0. */
void func_001F4928(ColiseumEmDisp *self, int on);
/* Set item box idx (0..6, element 0x1F + idx): its texture rectangle, value and X by mode and
 * D_00747A0C, then show or hide it. Nothing when idx >= 7. */
void func_001F4CA8(ColiseumEmDisp *self, unsigned short idx, int mode, int on);
/* Hide the status panel, then by mode: 1 shows only the frame, 2 sets the four gauges (percent)
 * and lights the first lit of num pips, any other leaves it hidden. */
void func_001F5650(ColiseumEmDisp *self, unsigned char mode, short gauge0, short gauge1,
                   short gauge2, short gauge3, short num, short lit);
/* Hide everything, show elements 0..9, elements 0x61..0x67 and the gauge block 0x50..0x60. */
void DispMenu_open(void *self);
/* Hide both marks of slot no and, if lit, show the left (right 0) or the right one. */
void Panel_showSlotMark(void *self, unsigned short no, int right, int lit);
/* Set column idx (0..6, element 0x26 + idx) to a number, nudged left by its digit count, and show or hide it. */
void CustomIDOwner_setColumnNumber(void *self, unsigned short idx, int number, int on);
/* Fill row idx (0..6) of the time table, or show its "no time" message when val is 0. */
void CustomIDOwner_setTimeRow(void *self, unsigned short idx, int val, int show);
/* Show or hide element 0x49 + value (value 0..6). */
void func_001F5278(void *self, unsigned short value, int on);
/* Place elements 8 and 9 at the Y of position idx (0..6) and show or hide them. */
void CustomIDWork_placeByIndex(ColiseumEmDisp *self, unsigned short idx, int on);
/* Show or hide elements 0x61..0x67. */
void CustomIDOwner_setAllShown(void *self, int on);
/* Scale bar element 102 to b / a (at most 1) of element 100's f6C and start the arrows 97 and 98 bobbing. */
void func_001F5510(char *p, int a, int b);
/* Move bar element 102 down by element 100's f6C times a3 / a1. */
void func_001F55C0(void *a0, int a1, int a2, int a3);

#endif
