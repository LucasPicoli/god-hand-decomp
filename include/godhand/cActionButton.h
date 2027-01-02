/* include/godhand/cActionButton.h - cActionButton, the on-screen action prompts.
 *
 * The manager hands out entries (func_001F7798 finds a free one). An entry
 * is one prompt: a priority, a matrix it is drawn with and up to a few
 * commands. setCommandList fills a fresh entry from a command list and
 * registers it. Each command is a 0xC-byte record that is split into
 * three parallel tables the entry points at (D_005685B0, D_00568650 and
 * D_005686A0 are the table storage).
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CACTIONBUTTON_H
#define GODHAND_CACTIONBUTTON_H

#include "godhand/cVecType.h"

struct cGameObj;

#define ACTBTN_ENT_USED    1            /* bit 0 of flags: the entry is in use */
#define ACTBTN_DEFAULT_LIFE 0x32
#define ACTBTN_DEFAULT_KIND 3

/* One command of a list. */
typedef struct COMMAND_LIST {
    int cmd;                            /* 0x00 */
    int id;                             /* 0x04 the command; the tables keep its low half */
    unsigned char arg;                  /* 0x08 */
    char unk09[3];
} COMMAND_LIST;                         /* 0xC */

typedef struct cActionButtonEnt {
    unsigned int flags;                 /* 0x00 */
    struct cActionButtonEnt *next;      /* 0x04 */
    char unk08[4];
    int unk0C;                          /* 0x0C */
    void (*unk10)();                    /* 0x10 callback */
    int unk14;                          /* 0x14 callback argument */
    int priority;                       /* 0x18 */
    int life;                           /* 0x1C */
    int unk20;                          /* 0x20 */
    int kind;                           /* 0x24 */
    void *matrix;                       /* 0x28 the matrix the prompt is drawn with */
    int index;                          /* 0x2C animation index being played */
    unsigned short counter;             /* 0x30 copy of the screen's list position */
    short frames;                       /* 0x32 countdown */
    unsigned char cmdNum;               /* 0x34 commands in the tables */
    unsigned char step;                 /* 0x35 */
    unsigned char state;                /* 0x36 1 while the countdown runs */
    char unk37[1];
    int *cmdTbl;                        /* 0x38 */
    unsigned short *idTbl;              /* 0x3C */
    unsigned char *argTbl;              /* 0x40 */
} cActionButtonEnt;                     /* 0x44 */

typedef struct cActionButton {
    char unk000[0xF4];
    char head[0x10];                    /* 0xF4 entry list heads */
    cActionButtonEnt ent[8];            /* 0x104 */
} cActionButton;

extern cActionButton D_00568288;        /* the action button manager */

/* Take a free entry of self and fill it; handler is the callback stored at unk10, a5 its
 * argument. Nothing happens when every entry is in use. */
void cActionButton_set(cActionButton *self, int priority, int life, int a3, void (*handler)(),
                       int a5, int kind);
/* The jump-down button's handler: puts the player in mode 0x32 while up, free and not caught. */
void func_002DCCD0(void);

/* Take a free entry, give it priority, matrix and the first num commands of list, and register
 * it. Returns the entry, or 0 when every entry is in use (0x1F7944). */
cActionButtonEnt *cActionButton_setCommandList(cActionButton *self, int priority, void *matrix,
                                               COMMAND_LIST *list, unsigned int num);

/* The command ids func_00125048 offers the player, in three groups. */
extern int D_003BD4A8[19];
extern int D_003BD4F8[8];
extern int D_003BD518[2];

extern int ReturnOne_1F6FA0(cActionButtonEnt *ent);
extern void BlendSetup_load(void *anim, int *cmdTbl, unsigned short *idTbl,
                          unsigned char *argTbl, short cmdNum, unsigned short start);

/* Set action button 0xB (handler func_002DBB90) while the player is up, free and not caught. */
void func_002DBB08(void);
/* Set action button 0xB, kind 0xC, for the enemy arg while the player is up,
 * free and not caught; the handler is func_002DC2F0 (func_002DC260) or
 * func_002DC670 (func_002DC5E0). */
void func_002DC260(void *arg);
void func_002DC5E0(void *arg);

/* Offer the stamp on the enemy target while the player is up, free and not caught: button 0xA,
 * handler func_002DBCA0 (002dba00.c). */
void SetActionStamp(struct cGameObj *target);
/* Offer the bomb kick (002dba00.c). */
void SetActionKickBomb(void);
/* Offer what lies at pos while the player is up, free and not caught: button 7, or 8 when
 * func_002DB7E0(pos) is nonzero (002dba88.c). The handler is func_002DBE08 (func_002DBD40),
 * func_002DC078 (func_002DBFB0) or func_002DC1D0 (func_002DC108). */
void func_002DBD40(cVec *pos);
void func_002DBFB0(cVec *pos);
void func_002DC108(cVec *pos);

/* One frame of the prompts (001f7360.c), and its parts: take the prompt display off (000000.c),
 * tick or clear the live entries (0013df70.c), show ent's prompt (001f7680.c; self is not used),
 * 1 when the pad trigger for ent's button (unk20, 0 to 3) is set (001f6fa8.c), nonzero when the
 * player can take ent's command now (001f7050.c), step a list entry's commands (001f50a0.c). */
void func_001F7360(cActionButton *self);
void Obj0000_Clear_Byte_D_003BD6E8_1380_94_Bit0_1F75B0(cActionButton *self);
void cActionButton_updateEntries(cActionButton *self);
void func_001F7680(cActionButton *self, cActionButtonEnt *ent);
int func_001F6FA8(cActionButtonEnt *ent);
int func_001F7050(cActionButtonEnt *ent);
int AnimNode_stepPlayback(cActionButtonEnt *self);

/* Clear the manager's entries (001169d8.c). */
void cActionButton_resetEntries(cActionButton *self);

#endif
