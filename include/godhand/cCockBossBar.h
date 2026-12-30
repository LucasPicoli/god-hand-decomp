/* include/godhand/cCockBossBar.h - cCockBossBar, the boss health bar of the cockfight.
 *
 * cCockBossBar is a cIDBase display object. roomInit loads the bar's
 * message pack for the room (once, through the disc reader), initialises
 * the display and looks up five display entries by id into `ent`.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CCOCKBOSSBAR_H
#define GODHAND_CCOCKBOSSBAR_H

#include "godhand/cIDBase.h"

struct cGameObj;

#define COCKBOSSBAR_ENT_NUM   5
#define COCKBOSSBAR_MSG_PACK  3         /* message pack number of the bar */
#define COCKBOSSBAR_F_READY   0x20000000 /* flags: set by roomInit */

typedef struct cCockBossBar {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x94 - sizeof(cIDBaseObj)];
    void *data;                         /* 0x94 the loaded message pack, 0 before the first load */
    int readId;                         /* 0x98 disc read request */
    struct cGameObj *boss;              /* 0x9C the enemy that puts itself here (0x206FCC), 0 when
                                         * there is none; func_0013C950 reads its hp */
    unsigned int flags;                 /* 0xA0 COCKBOSSBAR_F_READY; func_0013C950 sets bit 30 once
                                         * it has set the bar up (0x13CD04) */
    float unkA4;                        /* 0xA4 set to 1.0 by roomInit */
    char unkA8[0xB4 - 0xA8];
    short unkB4;                        /* 0xB4 cleared by roomInit */
    char unkB6[2];
    int unkB8;                          /* 0xB8 cleared by roomInit */
    cIDBaseEnt *ent[COCKBOSSBAR_ENT_NUM];   /* 0xBC display entries looked up by id 0..4 */
} cCockBossBar;

typedef char cCockBossBar_ent_check[(int)&((cCockBossBar *)0)->ent == 0xBC ? 1 : -1];

/* Move the bar; nothing until its data is loaded and a boss is set (0013c950.c). */
void func_0013C950(char *self);
/* Draw the bar when it has its data and a boss whose hpMax is set, is ready, neither game flag
 * stops the displays and the save state's bit 0 is clear (0013cf20.c). */
void IdDrawObj_transIfShown(cCockBossBar *self);

#endif
