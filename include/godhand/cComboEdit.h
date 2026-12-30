/* include/godhand/cComboEdit.h - the combo editor panel of the pause menu. */
#ifndef GODHAND_CCOMBOEDIT_H
#define GODHAND_CCOMBOEDIT_H

#include "godhand/cIDMenuPanel.h"

/* Picks a combo slot (cursor, or a special-move set when toggle is set), then a technique for it
 * from the record index list. Field names are ours. */
typedef struct cComboEdit {
    cIDPanelHead head;                  /* 0x00 */
    unsigned char unk64;                /* 0x64 GetTypeDefaultValue_16EDE0 picks result by it */
    char unk65[0x1C0 - 0x65];
    cIDBaseEnt *ent[22];                /* 0x1C0 */
    char unk218[0x25C - 0x218];
    signed char cursor;                 /* 0x25C combo slot, -1 = the slot count entry */
    signed char slotNum;                /* 0x25D */
    short row;                          /* 0x25E list row on the page */
    short top;                          /* 0x260 first record of the page */
    signed char category;               /* 0x262 */
    char unk263[0x284 - 0x263];
    signed char toggle;                 /* 0x284 1: edit the special-move sets */
} cComboEdit;

/* The input step: state 0 picks the slot, state 1 the technique. */
void func_0016DF38(cComboEdit *self);
/* Set head.result by unk64 (0: -1, 1: 10; 001004c8.c). */
void GetTypeDefaultValue_16EDE0(cComboEdit *self);

#endif
