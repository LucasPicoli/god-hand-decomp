/* include/godhand/cRoomSave.h - the per-room save pages.
 *
 * cRoomSave remembers what the player did in each room: which enemies are
 * dead and which one-shot slots are used. One page (cRoomSaveData, 0x1650
 * bytes) holds one room. Seven pages sit in the save block D_005E9CB8. The
 * object (D_005E8658) points `data` at the page of the current room, or at
 * its own spare page when the room has none in the table D_003C26C0.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CROOMSAVE_H
#define GODHAND_CROOMSAVE_H

#define ROOMSAVE_PAGE_NUM   7
#define ROOMSAVE_EM_NUM     0x40        /* enemy records per page */
#define ROOMSAVE_SLOT_NUM   0x100       /* one-shot slots per page */
#define ROOMSAVE_FREE_NUM   0x10
#define ROOMSAVE_NO_PAGE    0xFFFF      /* table end, and "room has no page" */

/* One enemy placement, in the room file (cEmSetFile) and as the room save
 * remembers it: packed into shorts (position in 1/20 units, heading in
 * 1/100 degrees). */
typedef struct cRoomSaveEm {
    short pos[3];                       /* 0x00 */
    short rot;                          /* 0x06 */
    unsigned int flags;                 /* 0x08 */
    int seNo;                           /* 0x0C */
    unsigned char appPattern;           /* 0x10 */
    unsigned char seBank;               /* 0x11 */
    unsigned char objNo;                /* 0x12 */
    unsigned char entryNo;              /* 0x13 cEmManage_GetEm's key */
    unsigned char dead;                 /* 0x14 1 once killed; EMSET_ENTRY_DONE: skip the entry */
    char unk15;
    short vital;                        /* 0x16 starting health, 0 keeps the default */
} cRoomSaveEm;                          /* 0x18 */

/* One placement as it comes from the room file (0x40 bytes), in floats. */
typedef struct cRoomSaveSrc {
    float pos[3];                       /* 0x00 */
    char unk0C[8];
    float rot;                          /* 0x14 radians */
    char unk18[8];
    unsigned int flags;                 /* 0x20 */
    int seNo;                           /* 0x24 */
    unsigned char appPattern;           /* 0x28 */
    unsigned char seBank;               /* 0x29 */
    unsigned char objNo;                /* 0x2A */
    unsigned char id;                   /* 0x2B */
    char unk2C[0x14];
} cRoomSaveSrc;                         /* 0x40 */

typedef char cRoomSaveEm_chk_vital[(int)&((cRoomSaveEm *)0)->vital == 0x16 ? 1 : -1];
typedef char cRoomSaveEm_size_check[(sizeof(cRoomSaveEm) == 0x18) ? 1 : -1];
typedef char cRoomSaveSrc_size_check[(sizeof(cRoomSaveSrc) == 0x40) ? 1 : -1];

/* One one-shot slot: a 64-bit key, empty while the key is 0. */
typedef struct cRoomSaveSlot {
    long key;                           /* 0x00 */
    unsigned char used;                 /* 0x08 */
    char unk09[7];
} cRoomSaveSlot;                        /* 0x10 */

typedef struct cRoomSaveData {
    unsigned int flags;                 /* 0x00 EMSET_LOADED (cEmSetParam.h) */
    char unk04[4];
    unsigned char emNum;                /* 0x08 enemy records in use */
    char unk09[3];
    cRoomSaveEm em[ROOMSAVE_EM_NUM];    /* 0x0C */
    char unk60C[4];
    cRoomSaveSlot slot[ROOMSAVE_SLOT_NUM]; /* 0x610 */
    int freeTbl[ROOMSAVE_FREE_NUM];     /* 0x1610 */
} cRoomSaveData;                        /* 0x1650 */

/* One row of the room table D_003C26C0. */
typedef struct cRoomSaveRow {
    unsigned short room;                /* 0x00 room id, ROOMSAVE_NO_PAGE ends the table */
    unsigned short page;                /* 0x02 page index, ROOMSAVE_NO_PAGE = none */
    char unk04[8];
    void (*move)(void);                 /* 0x0C cScenario_move runs it every frame */
    unsigned char type;                 /* 0x10 (lbu, func_002BE708) */
    char unk11[3];
} cRoomSaveRow;                         /* 0x14 */

extern cRoomSaveRow D_003C26C0[];                       /* the room table */
extern cRoomSaveData D_005E9CB8[ROOMSAVE_PAGE_NUM];     /* the saved pages */

typedef struct cRoomSave {
    cRoomSaveData *data;                /* 0x0000 page of the current room */
    cRoomSaveData spare;                /* 0x0008 used when the room has no page */
    int page;                           /* 0x1658 page index of the current room */
} cRoomSave;

typedef char cRoomSaveData_size_check[(sizeof(cRoomSaveData) == 0x1650) ? 1 : -1];
typedef char cRoomSave_size_check[(sizeof(cRoomSave) == 0x1660) ? 1 : -1];

/* Enemy record number idx of the current page, or 0 past the used count (00168080.c). */
cRoomSaveEm *cRoomSave_getEm(cRoomSave *self, unsigned int idx);
/* Number of enemy records in use on the current page (002af638.c). */
unsigned int func_002BEDD8(cRoomSave *self);

/* The record of the enemy with entry number id, or 0 (00168080.c). */
cRoomSaveEm *cRoomSave_findEm(cRoomSave *self, unsigned int id);

/* The row of D_003C26C0 for room, or 0; unused is not read. */
cRoomSaveRow *func_002C5028(void *unused, unsigned short room);

/* 1 when the one-shot slot named key is used, 0 when it isn't, key is 0 or no slot has that name
 * (00151630.c). long: cOmSetParam_setOmData compares this answer and func_001B8030's, which
 * is a long, with one register that holds 1 ($s6: 0x1C3D08, 0x1C3D44, 0x1C3DA4). As int, 160 for
 * 159 instructions. */
long func_002BED08(cRoomSave *self, unsigned long key);
/* The same in room's page; 0 when room is not in the current stage (002bb1f0.c). */
long ForwardCheckedRequest_2BED60(cRoomSave *self, int room, unsigned long key);

/* Put name, packed in a long, in the current page's first free one-shot slot (0x2BECC8 to
 * 0x2BECE4); nothing for 0. */
void func_002BECB0(cRoomSave *self, long name);

/* Sets the current page's count of enemy records (002af638.c). */
void func_002BEDC8(cRoomSave *self, int num);

/* Packs num records of the room file into the current page's enemy records (002bede8.c). */
void func_002BEDE8(cRoomSave *self, unsigned int num, const cRoomSaveSrc *src);

/* Run the room's save row for room id arg (002be708.c). */
void func_002BE708(void *self, int arg);

#endif
