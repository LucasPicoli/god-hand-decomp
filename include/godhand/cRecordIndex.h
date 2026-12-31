/* include/godhand/cRecordIndex.h - a pool of 0x24-byte records addressed
 * through a byte index.
 *
 * The object at D_005FEC58 holds a pointer to a table of records, a record
 * count and a byte array at +0x14 that maps an index to a record number.
 * func_002C9008 reads it and the skill-slot helpers around 0x002C9AD0 read
 * the same byte array to get a skill id. Field names are ours, taken from
 * the methods that touch them; unkNNN stays where nobody has named a field.
 */
#ifndef GODHAND_CRECORDINDEX_H
#define GODHAND_CRECORDINDEX_H
/* The object the header comment describes; the record is defined below. */
extern struct cRecordIndex D_005FEC58;

#include "godhand/cCoreSave.h"

#define RECORDINDEX_RECORD_SIZE 0x24
#define RECORDINDEX_INDEX_NUM   0x80

/* One skill-table record, 0x24 bytes. */
typedef struct cRecordEntry {
    char unk00[0xC];
    union {
        unsigned int flags;         /* 0x0C bit 0: owned from the start */
        unsigned char flagByte;     /* 0x0C byte view: func_002C90A0 reads it with lbu (the word: 2 words off) */
    } u;
    unsigned short msgNo;           /* 0x10 the technique's name is message 0x304E + msgNo
                                     * (func_0016C730, lhu at 0x16CBDC); the name is ours */
    unsigned short stage;           /* 0x12 stage required to unlock, 0 = none */
    short unk14;                    /* 0x14 func_002C8EF8 copies unk18 here (first record) */
    char unk16[2];
    short unk18;                    /* 0x18 the technique id the combo editor reads (lh) */
    short needSkill;                /* 0x1A prerequisite skill id, -1 = none */
    char unk1C[8];
} cRecordEntry;

typedef char cRecordEntry_size_check[sizeof(cRecordEntry) == RECORDINDEX_RECORD_SIZE ? 1 : -1];
typedef char cRecordEntry_chk_unk14[(int)&((cRecordEntry *)0)->unk14 == 0x14 ? 1 : -1];
typedef char cRecordEntry_chk_unk18[(int)&((cRecordEntry *)0)->unk18 == 0x18 ? 1 : -1];
typedef char cRecordEntry_chk_needSkill[(int)&((cRecordEntry *)0)->needSkill == 0x1A ? 1 : -1];

typedef struct cRecordIndex {
    cRecordEntry *table;                    /* 0x00 first record, null while unloaded */
    int unk04;                              /* 0x04 */
    int unk08;                              /* 0x08 */
    unsigned int count;                     /* 0x0C number of valid indexes */
    unsigned int limit;                     /* 0x10 highest index the caller may ask for */
    signed char index[RECORDINDEX_INDEX_NUM]; /* 0x14 index -> record number (or skill id) */
    cCoreSaveCombo combo[CORESAVE_COMBO_SETS]; /* 0x94 combo copy saved during list modes 3/4 */
} cRecordIndex;                         /* 0x16C: combo ends at 0x94 + 6 * 0x24 */

typedef char cRecordIndex_chk_combo[(int)&((cRecordIndex *)0)->combo == 0x94 ? 1 : -1];
typedef char cRecordIndex_size_check[sizeof(cRecordIndex) == 0x16C ? 1 : -1];

/* Load the skill table from the system data file (the header's table at 0x14,
 * or at 0x18 when debugFlags has 0x800 or the language isn't 0). When its
 * 12-byte head is "SLD", keep the head, point table at the records, copy the
 * first record's unk18 to unk14 when unk08 is 1, rebuild the index
 * in mode 0, sort it and return 1. Otherwise clear the index and return 0. */
int func_002C8EF8(cRecordIndex *self);

/* Rebuild the index of the skills list mode `mode` (0 to 16) shows and set
 * limit to their count; modes 3 and 4 also copy the combos from and back to
 * the save record. With no table loaded it only clears the index. Mode 3 also
 * gives level 2 to each record with no level whose stage is cleared (or that
 * has no stage, or any clear); mode 4 builds no index and resets every level-2
 * record to -1. */
void func_002C90A0(cRecordIndex *self, unsigned char mode);
/* The record of list entry i, or 0 with no table or when i is out of range (002c9008.c). */
cRecordEntry *func_002C9008(cRecordIndex *self, int i);
/* Record number i itself (not looked up through index[]), or 0 with no table or when i is out of
 * range (001fe1e0.c). */
cRecordEntry *func_002C9060(cRecordIndex *self, unsigned int i);
/* Take the skill off entry i at level 1 (00143b70.c). */
void cRecordIndex_clearSkillIfLevel1(cRecordIndex *self, int i);

/* The x scales of the category titles, per language. */
typedef struct cRecordTitleScl {
    float f[10];
} cRecordTitleScl;

typedef struct cRecordTitleSclTbl {
    cRecordTitleScl lang[5];
    float unkC8[8];
} cRecordTitleSclTbl;

extern cRecordTitleSclTbl D_0041F250;

/* The number of records the current list mode shows. A getter is our guess: retail forms the
 * object's address and reads 0x10 off it (0x16E260, 0x16E264). */
static __inline__ unsigned int cRecordIndex_getLimit(cRecordIndex *self)
{
    return self->limit;
}

/* Sort the first limit entries of index by the records' signed halfword at 0x14
 * (002c9950.c). */
void func_002C9950(cRecordIndex *self);
/* With a table loaded: give the save record's skill index[index] level value; skill a level b;
 * skill index[index] level -1 (002c9b78.c). */
void func_002C9BB0(cRecordIndex *self, int index, unsigned char value);
void func_002C9B78(cRecordIndex *self, int a, unsigned char b);
void func_002C9BF8(cRecordIndex *self, int index);
/* 1 for record numbers 0x1A, 0x20, 0x5C and 0x5D, else 0; self isn't read. */
int func_002C97C8(cRecordIndex *self, int id);
/* List mode 5 to 16's step for record id: give a record owned from the start
 * level 0 if it has none, then add id to the index at *num (and count *num up)
 * when the player has its skill and the record's flag word has mask set (set 1)
 * or clear (set 0). */
void func_002C9818(cRecordIndex *self, int id, int *num, int mask, unsigned char set);

#endif
