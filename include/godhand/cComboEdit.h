/* include/godhand/cComboEdit.h - the combo editor panel of the pause menu. */
#ifndef GODHAND_CCOMBOEDIT_H
#define GODHAND_CCOMBOEDIT_H

#include "godhand/cIDMenuPanel.h"
#include "godhand/cModel.h"
#include "godhand/pl00.h"

#define COMBOEDIT_ENT_NUM       59      /* entries of the main display */
#define COMBOEDIT_LIST_ENT_NUM  39      /* entries of listBase */
#define COMBOEDIT_INPUTS        5       /* combo inputs shown at once */

/* Picks a combo slot (cursor, or a special-move set when toggle is set), then a technique for it
 * from the record index list. Field names are ours. */
typedef struct cComboEdit {
    cIDPanelHead head;                  /* 0x00 */
    unsigned char unk64;                /* 0x64 GetTypeDefaultValue_16EDE0 picks result by it */
    char unk65[0x80 - 0x65];
    cIDBaseEnt *ent[COMBOEDIT_ENT_NUM]; /* 0x080 */
    char unk16C[0x170 - 0x16C];
    cIDBaseObj listBase;                /* 0x170 the technique list */
    char unk1B8[0x1C0 - 0x1B8];
    cIDBaseEnt *listEnt[COMBOEDIT_LIST_ENT_NUM]; /* 0x1C0 */
    signed char cursor;                 /* 0x25C combo slot, -1 = the slot count entry */
    signed char slotNum;                /* 0x25D */
    short row;                          /* 0x25E list row on the page */
    short top;                          /* 0x260 first record of the page */
    signed char category;               /* 0x262 */
    char unk263;
    pl00 *player;                       /* 0x264 shows the combos while the screen is up */
    char unk268[0x270 - 0x268];
    cVec target;                        /* 0x270 rotation given back to the player on close */
    char unk280[0x284 - 0x280];
    signed char toggle;                 /* 0x284 1: edit the special-move sets */
    char unk285[0x290 - 0x285];
    cIDBaseObj inputBase;               /* 0x290 the last inputs of the shown combo */
    char unk2D8[0x2E0 - 0x2D8];
    short inputTimer[COMBOEDIT_INPUTS]; /* 0x2E0 frames each shown input stays up */
    char unk2EA[2];
    int input[COMBOEDIT_INPUTS];        /* 0x2EC input shown in each place */
    short combo;                        /* 0x300 technique the player is showing */
    unsigned short prevSeq;             /* 0x302 player's seqFlags last frame */
    unsigned short inputNo;             /* 0x304 next input of the combo */
    char unk306[2];
    unsigned int flags;                 /* 0x308 bit 0: no cursor */
} cComboEdit;

/* Show technique id's ratings on the main display (0016ee10.c). */
void func_0016EE10(cComboEdit *self, unsigned short id);
/* The input step: state 0 picks the slot, state 1 the technique. */
void func_0016DF38(cComboEdit *self);
/* Set head.result by unk64 (0: -1, 1: 10; 001004c8.c). */
void GetTypeDefaultValue_16EDE0(cComboEdit *self);

#endif
