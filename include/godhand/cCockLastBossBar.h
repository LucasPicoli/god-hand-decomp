/* include/godhand/cCockLastBossBar.h - cCockLastBossBar, the final boss health bar of the cockfight.
 *
 * Same layout as cCockBossBar up to 0xA4, with four display entries at
 * 0xC0 and four flag bytes at 0x79 to 0x7C that roomInit clears.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CCOCKLASTBOSSBAR_H
#define GODHAND_CCOCKLASTBOSSBAR_H

#include "godhand/cIDBase.h"

#define COCKLASTBOSSBAR_ENT_NUM   4
#define COCKLASTBOSSBAR_MSG_PACK  0x1C  /* message pack number of the bar */
#define COCKLASTBOSSBAR_F_READY   0x20000000 /* flags: set by roomInit */
#define COCKLASTBOSSBAR_F_INIT    0x40000000 /* flags: the bars have been set to full */
#define COCKLASTBOSSBAR_HOLD      40         /* frames the marker holds after the level changes */

typedef struct cCockLastBossBar {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x79 - sizeof(cIDBaseObj)];
    unsigned char flag79;               /* 0x79 */
    unsigned char flag7A;               /* 0x7A */
    unsigned char flag7B;               /* 0x7B */
    unsigned char flag7C;               /* 0x7C */
    char unk7D[0x94 - 0x7D];
    void *data;                         /* 0x94 the loaded message pack, 0 before the first load */
    int readId;                         /* 0x98 disc read request */
    struct cGameObj *boss;              /* 0x9C the boss, 0 when there is none */
    unsigned int flags;                 /* 0xA0 COCKLASTBOSSBAR_F_* */
    float unkA4;                        /* 0xA4 set to 1.0 by roomInit */
    float drain;                        /* 0xA8 marker level, eases down to level */
    float last;                         /* 0xAC level last frame */
    float drainFrom;                    /* 0xB0 marker level just after the level changed */
    float level;                        /* 0xB4 2 * hp / hpMax, one unit for each bar */
    float drainPrev;                    /* 0xB8 marker level before the last easing step */
    unsigned char drainAlpha;           /* 0xBC alpha of the two marker entries */
    char unkBD;
    unsigned short hold;                /* 0xBE frames left before the marker moves */
    cIDBaseEnt *ent[COCKLASTBOSSBAR_ENT_NUM];   /* 0xC0 looked up by id 0..3: upper bar, upper
                                                 * marker, lower bar, lower marker */
} cCockLastBossBar;

/* Follow the boss's hp with the two bars and their markers (0013e970.c). */
void func_0013E970(cCockLastBossBar *self);
/* Draw the bar (0013eba0.c). */
void func_0013EBA0(cCockLastBossBar *self);

#endif
