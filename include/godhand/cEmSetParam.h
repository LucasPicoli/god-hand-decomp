/* include/godhand/cEmSetParam.h - cEmSetParam, the room's enemy placement list.
 *
 * A room file holds a table of enemy placements (the game's SET_EM_DATA
 * source records). cEmSetParam_setEmData checks the file tag, hands the entry
 * array to the room save D_005E8658 and keeps the file and the array
 * pointer in the cEmSetParam object (D_00586AB0). setEmAll walks the table
 * once to load every needed actor and sound bank, then creates the enemies
 * of every entry that is not marked done. setEm creates one entry's enemy.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact. A field we can't name yet keeps its offset as its name
 * (unkNN). The file's records are cRoomSaveSrc; the room save keeps each as a cRoomSaveEm
 * (func_002BEDE8, cRoomSave.h).
 */
#ifndef GODHAND_CEMSETPARAM_H
#define GODHAND_CEMSETPARAM_H

#include "godhand/cEmManage.h"
#include "godhand/cRoomSave.h"
#include "godhand/fpu.h"

#define EMSET_TAG        0x534D45     /* "EMS", the first word of a room file */
#define EMSET_LOADED     0x80000000   /* cRoomSaveData.flags: file in use */
#define EMSET_OBJ_BASE   0x200        /* an entry's objNo / seBank add this */
#define EMSET_STOP       1            /* cEmSetParam.stopFlag */
#define EMSET_ENTRY_DONE 1            /* cRoomSaveEm.dead: already created */
#define EMSET_ENTRY_HELD 0x80000000   /* cRoomSaveEm.flags: setEmAll leaves it out (0x294E10);
                                       * setEm clears it and creates the enemy */

/* Entry positions are stored in 1/20 units, rotation in 1/100 degrees. */
#define EMSET_POS_SCALE  0.05f
#define EMSET_POS_PER_UNIT 20.0f   /* 1 / EMSET_POS_SCALE */
#define EMSET_ROT_SCALE  0.017453292f
#define EMSET_ROT_PER_RAD 57.2957763671875f  /* 1 / EMSET_ROT_SCALE, as the game rounds it */

/* The room file: its tag, the entry count and the entries from 0x0C on. */
typedef struct cEmSetFile {
    int tag;                        /* 0x00 EMSET_TAG */
    int entryNum;                   /* 0x04 */
    int unk08;
    cRoomSaveSrc entry[1];          /* 0x0C 0x40 apart (0x2BEEE4) */
} cEmSetFile;

typedef struct cEmSetParam {
    unsigned char stopFlag;         /* 0x00 EMSET_STOP: skip the next setEmAll */
    char unk01[3];
    int unk04;                      /* 0x04 actor id whose sounds func_00294F70 loads (0x294FA0) */
    cEmSetFile *file;               /* 0x08 the file validated by cEmSetParam_loadSetFile */
    cRoomSaveSrc *entry;            /* 0x0C its entry array */
    cRoomSaveEm saved[2];           /* 0x10 enemies func_002956F0 keeps (0x295664 to 0x295690) */
} cEmSetParam;

#define EMSETPARAM_OFFSET(field) ((int)&((cEmSetParam *)0)->field)
typedef char cEmSetParam_chk_file[EMSETPARAM_OFFSET(file) == 0x8 ? 1 : -1];
typedef char cEmSetParam_chk_entry[EMSETPARAM_OFFSET(entry) == 0xC ? 1 : -1];
typedef char cEmSetFile_chk_entry[(int)&((cEmSetFile *)0)->entry == 0xC ? 1 : -1];

/* The room save (0x2BF8E0 passes it to cRoomSave_systemInit) and the one cEmSetParam object. */
extern cRoomSave D_005E8658;
extern cEmSetParam D_00586AB0;

void cEmSetParam_updateSetDataVital(cEmSetParam *self, int id, int vital);   /* definition in 00294b60.c */

/* Forget the room's set file (cemsetparam_roominit.c). */
void cEmSetParam_roomInit(cEmSetParam *self);
/* Clear the saved records for a new room (001b9030.c). */
void cEmSetParam_resetRoom(cEmSetParam *self);
/* Check the room's set file, and create its enemies when it checks out. */
int cEmSetParam_loadSetFile(cEmSetParam *self, cEmSetFile *file);
/* Load the data and sounds of every enemy the room still has, then create them, but only clear
 * stopFlag when it is EMSET_STOP. */
void cEmSetParam_setEmAll(cEmSetParam *self);
/* Create the enemy that entry places: the new enemy, or 0 (002951b0.cc). */
cEmActor *func_002951B0(cEmSetParam *self, cRoomSaveEm *entry);
/* Load actor 0x209, 0x220 or 0x223 and its sounds: the one unk04 of p, a cEmSetParam, names, or
 * else one picked by the room. Nothing in room 0x506 (00294f70.c). */
void func_00294F70(char *p);
/* Create the enemy of each of the two records a0, a cEmSetParam, keeps from 0x10 that is in use,
 * give it the record's health, put its actor id in unk04 and free the record. 1 when there was one;
 * 0 at once in the extra game (00171020.c). */
int UpdateSlotCurValues_295860(char *a0);
/* The first of self's two saved records that is free (entryNo 0), or 0 (001fe1e0.c). */
cRoomSaveEm *func_00295660(cEmSetParam *self);
/* Keep a live 0x220 or 0x223 enemy in a free saved record (002956f0.c). */
void func_002956F0(cEmSetParam *self, cEmActor *actor);
void cEmSetParam_setEmData(cEmSetParam *self, cEmSetFile *file);

/* A record's stored coordinate as a length. The helper is our guess. With "(float)n" in it, 26
 * words of cEmSetParam_getSetDataPos differ (of 47), as all three shorts are loaded first, and 19
 * of cEmSetParam_setEmAll (of 180; 0x294E24 to 0x294E5C). */
static __inline__ float storedLen(int n)
{
    float f;

    FPU_FROM_INT(f, n);
    return f * EMSET_POS_SCALE;
}

#endif /* GODHAND_CEMSETPARAM_H */
