/* include/godhand/cOmEntry.h - an object with an entry in the save record's item table
 * (D_00569B70): func_001C0450 registers it again when it changes, and cCoreSave_spawnItems
 * rebuilds it. The items (retail's cOmItem) are such objects. Field names are ours. */
#ifndef GODHAND_COMENTRY_H
#define GODHAND_COMENTRY_H

#include "godhand/cOmBase.h"

/* Bits of cOmEntry.state. */
#define OMENTRY_SCR_CHECK     0x01      /* picked up only with a clear line to the player
                                         * (cOmItem_setScrCheck) */
#define OMENTRY_FIX_POS_BIT   1         /* bit number: stays where it is, no fall and no spin
                                         * (cOmItem_setFixPos, 0x1C0770, 0x1C0A78) */
#define OMENTRY_RANGE_LONG    0x04      /* the far pick-up range (cOmItem_setGetRangeLong) */

typedef struct cOmEntry {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    float gravity;                      /* 0x600 taken off fall.y each frame (0x1C0838) */
    char unk604[0x610 - 0x604];
    cVec fall;                          /* 0x610 velocity while it drops (0x1C07FC) */
    float startY;                       /* 0x620 height the drop started at (0x1C07C0) */
    char unk624[0x630 - 0x624];
    struct cGameObj *parent;            /* 0x630 what it hangs on, or 0 (func_001C2378) */
    int parentIdx;                      /* 0x634 the parent's child it follows */
    char unk638[0x640 - 0x638];
    cVec parentOfs;                     /* 0x640 its place in that child's space */
    char unk650[0x660 - 0x650];
    unsigned char unk660;               /* 0x660 set to 1 when it is taken (0x1C0E24) */
    char unk661;
    unsigned short entryId;             /* 0x662 id the entry is registered under */
    char unk664[0x668 - 0x664];
    long blockObj;                      /* 0x668 name of the object to break first, 0 for none
                                         * (cOmItem_setBlockObj) */
    int prompt;                         /* 0x670 button prompt (0x1C0C98), or ENTRY_NO_PROMPT */
    unsigned char pressed;              /* 0x674 set by the prompt's handler (0x1C20C8) */
    unsigned char unk675;               /* 0x675 set to 1 when it is taken (0x1C0E30) */
    unsigned char state;                /* 0x676 state bits; with bit 1 the rotation is watched */
    unsigned char statePrev;            /* 0x677 state at the last registration */
    cOmBase *reel;                      /* 0x678 the reel shown over an opened box (0x1C1E20) */
    int dropItemPrev;                   /* 0x67C dropItem at the last registration */
    struct cDamageGive *give;           /* 0x680 hit volume of actor 0x3ED (0x1C19EC) */
} cOmEntry;

typedef char cOmEntry_chk_state[(int)&((cOmEntry *)0)->state == 0x676 ? 1 : -1];
typedef char cOmEntry_chk_give[(int)&((cOmEntry *)0)->give == 0x680 ? 1 : -1];

/* prompt of an entry that is taken without a button, or after its button (0x1C0BF8, 0x1C0D64) */
#define ENTRY_NO_PROMPT       0x31

struct PromptOwner;

/* Put the item at pos and keep it there: OMENTRY_FIX_POS_BIT (cOmItem.c). */
void cOmItem_setFixPos(cOmEntry *self, const cVec *pos);
/* Offer the object's button prompt, number 6 (0012bb38.c). */
void PromptOwner_offerActionPrompt(struct PromptOwner *owner);
/* True when the player is in pick-up range (001c20d8.c). */
int func_001C20D8(cOmEntry *self);
/* 1 for the items that snap to the scene's hit node: actors 0x3BC, 0x3D9 and 0x3E3. */
int IsSpecialAnim_1C24A0(void *a0);
/* Follow the parent's child (00155138.c). */
void func_001C2378(cOmEntry *self);
/* Pay out gold at the object (001c2408.c). */
void func_001C2408(struct cGameObj *self, int gold);
/* Take the item: step 4, and free its entry (0014ff00.c). */
void func_001C24E8(struct cGameObj *a0);
/* The prompt's handler: sets pressed (0013c618.c). */
void SetField_674_1C20C8(char *a0);
/* Nonzero when the player faces the object (001c26b8.c). */
int cGameObj_isFacedByPlayer(struct cGameObj *self);

#endif /* GODHAND_COMENTRY_H */
