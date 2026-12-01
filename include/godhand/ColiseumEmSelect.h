/* include/godhand/ColiseumEmSelect.h - ColiseumEmSelect, the coliseum enemy pick screen.
 *
 * The screen is a large object (more than 0x37E0 bytes). The fields below
 * are the ones the recovered methods touch; the rest stays unkNNN.
 * func_001F46E0 releases the sub-object at 0x60 (a cIDBase). cardNode at
 * 0x37D8 is a heap node owned by the screen; the node's word at -0x20 is its
 * heap. Offsets are exact.
 */
#ifndef GODHAND_COLISEUMEMSELECT_H
#define GODHAND_COLISEUMEMSELECT_H

/* The global record at **D_003C2384; only the two words cleared at close are named. */
typedef struct ColiseumHost {
    char unk00[0xA8];
    int pickA;                  /* 0xA8 */
    int pickB;                  /* 0xAC */
} ColiseumHost;

typedef struct ColiseumEmSelect {
    char unk000[0x04];
    int vtIndex;                /* 0x04 index into the D_003BF0A8 dispatch table */
    char unk008[0x60 - 8];
    char idBase[0x10];          /* 0x60 sub-object released at close */
    char unk70[0x37D8 - 0x70];
    int *cardNode;              /* 0x37D8 heap node, 0 when none */
} ColiseumEmSelect;

/* Methods of the display at idBase (0x60); each takes the display. */
/* Release, move (after running the elements) or draw the ID base. */
void func_001F46E0(void *a0);
void func_001F4700(void *a0);
void func_001F4758(void *a0);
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
void CustomIDWork_placeByIndex(char *self, unsigned short idx, int on);
/* Show or hide elements 0x61..0x67. */
void CustomIDOwner_setAllShown(void *self, int on);
/* Scale bar element 102 to b / a (at most 1) of element 100's f6C and start the arrows 97 and 98 bobbing. */
void func_001F5510(char *p, int a, int b);
/* Move bar element 102 down by element 100's f6C times a3 / a1. */
void func_001F55C0(void *a0, int a1, int a2, int a3);

#endif
