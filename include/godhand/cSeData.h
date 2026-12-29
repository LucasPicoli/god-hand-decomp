/* include/godhand/cSeData.h - one sound-effect bank slot of the sound manager.
 *
 * cSnd keeps CSND_SE_ENTRY_NUM of these at cSnd.seTable; cSnd_GetSeData(cSnd, n)
 * returns slot n.
 * Field names are ours, taken from the methods that read and write them.
 */
#ifndef GODHAND_CSEDATA_H
#define GODHAND_CSEDATA_H

struct cHeap;                           /* heapArena.h */
struct SndBankHdr;                      /* sndBank.h */

#define CSEDATA_STATE_FREE    0
#define CSEDATA_STATE_LOADING 1
#define CSEDATA_STATE_ALIVE   2
#define CSEDATA_STATE_FAILED  3

/* The image of a sound-effect bank as read from disc. */
typedef struct cSeBuf {
    char unk00[4];
    float version;              /* 0x04 1.1 */
    int f08;                    /* 0x08 */
    unsigned char relocated;    /* 0x0C pointers below already rebased */
    char unk0D[3];
    int f10;                    /* 0x10 */
    char unk14[4];
    int f18;                    /* 0x18 */
    char unk1C[4];
    int f20;                    /* 0x20 */
    int f24;                    /* 0x24 */
    int f28;                    /* 0x28 */
    int f2C;                    /* 0x2C */
    int f30;                    /* 0x30 */
} cSeBuf;

/* One sound-effect bank slot. */
typedef struct cSeData {
    int state;                  /* 0x00 CSEDATA_STATE_* */
    unsigned int flags;         /* 0x04 load progress bits */
    struct cHeap *pool;         /* 0x08 allocator the bank is read into */
    cSeBuf *head;               /* 0x0C */
    cSeBuf *buf;                /* 0x10 the bank image */
    struct SndBankHdr *f14;     /* 0x14 the bank header the sound driver gets (0x2CFB7C) */
    int sysMem;                 /* 0x18 IOP memory, freed on release */
    int f1C;                    /* 0x1C */
    int f20;                    /* 0x20 */
    int f24;                    /* 0x24 */
    int f28;                    /* 0x28 */
    int bankId;                 /* 0x2C the sound driver takes it as a short */
    int f30;                    /* 0x30 */
    int f34;                    /* 0x34 */
    int f38;                    /* 0x38 */
    int owner;                  /* 0x3C the id cSeData_LoadNumbered loaded it for (0x2CF73C);
                                 * an enemy bank has its group's first id, slot 2 the room id
                                 * (0x2CAD10) or 0x100 (0x2CAD30). -1 when released
                                 * (0x2CF428), 0x7FFFFFFF (0x2CF650) until the image's own id
                                 * takes its place (0x2CFADC) */
} cSeData;                      /* 0x40 */
typedef char cSeData_size_check[sizeof(cSeData) == 0x40 ? 1 : -1];

/* Load bank `bankId` for `owner` through cSeData_LoadFile: 1 when the load
 * started, with owner kept in the slot; 0 when the file can't be read, or when
 * the slot is in use and bit 31 of D_00747A2C is clear (0x2CF630). */
int cSeData_LoadNumbered(cSeData *d, int bankId, int owner);
/* Load bank `bankId` from the file called name; 1 when the read started, 0 otherwise (0x2CF600). */
int cSeData_LoadFile(cSeData *d, int bankId, char *name);
/* Write the file name of bank `bankId` for `owner` into name; a bank id without one leaves it
 * alone (0x2CFE68). */
void cSeData_MakeFileName(cSeData *d, int bankId, int owner, char *name);
/* Is the bank loaded, and did loading it fail? */
int cSeData_IsAlive(cSeData *d);
int cSeData_IsFailed(cSeData *d);
/* Stop the bank's voices and free what the slot holds. */
void cSeData_Release(cSeData *d);

#endif /* GODHAND_CSEDATA_H */
