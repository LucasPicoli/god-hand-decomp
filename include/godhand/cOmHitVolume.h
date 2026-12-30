/* include/godhand/cOmHitVolume.h - a cOmBase object that owns a damage-take volume.
 *
 * The setup routines of this family (SpawnDamageTakeVolume* and their siblings) run cOmBase's
 * initial method (func_001B6FB8), build two or three float vectors on the stack, ask the damage manager for a
 * damage-take unit, register the box with it, then fill the tail of the record that follows the
 * cOmBase part: five cleared or constant words, an entry table at 0x620 and its count.
 *
 * Offsets are exact. A field nobody has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMHITVOLUME_H
#define GODHAND_COMHITVOLUME_H

#include "godhand/cOmBase.h"

typedef struct cOmHitVolume {
    cOmBase base;                       /* 0x000 */
    char unk5E0[4];
    int unk5E4;                         /* 0x5E4 effect the method at 0xAC starts (0x1A41B4,
                                         * 0x1C2BC8): cleared at setup, 1 in cOm49 (0x1A3F90) */
    int unk5E8;                         /* 0x5E8 cleared at setup */
    int unk5EC;                         /* 0x5EC 0, 7 or 0x11 at setup, per kind */
    int unk5F0;                         /* 0x5F0 cleared at setup */
    short unk5F4;                       /* 0x5F4 -1 at setup */
    short unk5F6;                       /* 0x5F6 0 or 0x2E at setup, per kind */
    char unk5F8[8];
    void *damageTake;                   /* 0x600 the unit the damage manager returned, 0 when none */
    void *damageGive;                   /* 0x604 damage-give unit, on the kinds that have one */
    void *table;                        /* 0x608 points at tableData */
    signed char count;                  /* 0x60C number of table entries in use; signed: lb at
                                         * 0x1C28D4. cOmScrfix breaks off parts 1 to count - 1
                                         * (0x1C35B8) */
    char unk60D[3];
    short timer610;                     /* 0x610 cOmBase_tickModeTableSkip381 counts it down
                                         * (0x1C29F0) */
    char unk612[0x620 - 0x612];
    char tableData[1];                  /* 0x620 */
} cOmHitVolume;

#define COMHITVOLUME_OFFSET(f) ((int)&((cOmHitVolume *)0)->f)
typedef char cOmHitVolume_chk_hp[COMHITVOLUME_OFFSET(base.hp) == 0x54A ? 1 : -1];
typedef char cOmHitVolume_chk_table[COMHITVOLUME_OFFSET(table) == 0x608 ? 1 : -1];
typedef char cOmHitVolume_chk_count[COMHITVOLUME_OFFSET(count) == 0x60C ? 1 : -1];
typedef char cOmHitVolume_chk_timer[COMHITVOLUME_OFFSET(timer610) == 0x610 ? 1 : -1];
typedef char cOmHitVolume_chk_data[COMHITVOLUME_OFFSET(tableData) == 0x620 ? 1 : -1];

/* cOmScrfix's initial method (its table D_00429C80 holds it at 0x429CC4), which the setups of the
 * family call: it cuts parts 1 to count - 1 loose (001c28a0.cc). Returns 1. */
int func_001C28A0(cOmHitVolume *self);

/* cOmScrfix breaking apart (001c3540.cc). */
void func_001C3540(cOmHitVolume *self);
/* Detach part no and launch its debris record, table[no] (001c3090.cc). */
void func_001C3090(cOmHitVolume *self, unsigned int no, cVec *vel, cVec *spin);

/* cOm49's method at 0xAC of its table D_00427148 (0x4271F4): start the hit effect unk5E4 and play
 * the hit sound. */
void func_001A4010(cOmHitVolume *self);

#endif
