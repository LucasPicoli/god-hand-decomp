/* include/godhand/cDataManager.h - the loaded-data cache.
 *
 * cDataManager keeps an array of 0x5C-byte slots. Each slot holds one loaded
 * data file, found by a numeric kind. Callers ask for a kind, get the load
 * address back and the slot counts the use. A negative use count means the
 * slot is pinned and never counted down.
 *
 * Method names come from the retail symbol table. Field names are ours, taken
 * from the methods that read and write them. Offsets are exact. A field we
 * can't name yet stays as unkNN padding.
 */
#ifndef GODHAND_CDATAMANAGER_H
#define GODHAND_CDATAMANAGER_H

#define CDATA_SLOT_SIZE     0x5C
#define CDATA_USE_PINNED    (-100)      /* useCount value that pins a slot */
#define CDATA_FLAG_BUSY     0x4         /* bit 2 of flags: slot is reserved */
#define SLOT_STATE_IDLE     8           /* state of an empty slot */
#define CDATA_SLOT_REF_NUM  4           /* entries of cDataSlot.refKind */
#define CDATA_REF_NONE      0xFFFF      /* an empty refKind entry (0x1FF05C) */
#define CDATA_REF_FFFE      0xFFFE      /* the entry func_001FE748 looks for (0x1FE7B0) */

typedef struct cDataSlot {
    int state;                          /* 0x00 0 after cDataHolder_systemInit, 1 loading, 2 loaded,
                                         *      3 a use counted, 4 last use released, 5 released,
                                         *      8 idle (SLOT_STATE_IDLE); func_001FF110 sets 6 and 7 */
    int useCount;                       /* 0x04 */
    int flags;                          /* 0x08 bit 0 the read was started, bit 2 CDATA_FLAG_BUSY */
    int result;                         /* 0x0C func_003078E0(kind); -1 after systemInit */
    void *data;                         /* 0x10 load address of the data */
    void *arg;                          /* 0x14 passed on to cDvd_ReadAlloc */
    int unk18;                          /* 0x18 */
    int handle;                         /* 0x1C cDvd_ReadAlloc's handle, 0 if it failed */
    int kind;                           /* 0x20 numeric id of the data */
    int seHandle[10];                   /* 0x24 sound-effect handles, -1 when none */
    int refKind[CDATA_SLOT_REF_NUM];    /* 0x4C kind numbers listed on the slot */
} cDataSlot;                            /* 0x5C */
typedef char cDataSlot_chk_refKind[((int)&((cDataSlot *)0)->refKind == 0x4C) ? 1 : -1];
typedef char cDataSlot_size_check[(sizeof(cDataSlot) == CDATA_SLOT_SIZE) ? 1 : -1];

typedef struct cDataManager {
    int unk00;
    int slotNum;                        /* 0x04 */
    cDataSlot *slot;                    /* 0x08 */
} cDataManager;

void cDataHolder_systemInit(cDataSlot *slot);            /* reset the slot */
extern int func_001FF0D8(cDataSlot *slot);               /* 1 when the slot holds data */
extern void func_001FF090(cDataSlot *slot);              /* count one more use */
extern void *FileLoadRec_start(cDataSlot *slot, int kind, void *buf);  /* start the load */
extern int UpdateStateReady_1FF238(cDataSlot *slot);     /* 0 while loading */
extern int ResetSlotState_1FF2E0(cDataSlot *slot, int arg);
extern void cScenario_sleepFrames(unsigned short frames);        /* wait */
extern void func_001FF110(cDataSlot *slot);              /* step the slot's state */
extern int func_001FF6E0(cDataSlot *slot, int kind);     /* 1 when refKind lists kind */
/* Empty every refKind entry equal to kind; 1 when one was and the other three were empty. */
extern int func_001FF710(cDataSlot *slot, int kind);
/* 1 when the slot is still in use, or when its sound entries were released, its data freed and its
 * state set to SLOT_STATE_IDLE; 0 when it is pinned (useCount < 0), flagged to stay (flag bit 1),
 * or the release fails. */
extern int cDataManager_retireSlot(cDataSlot *slot);

extern int func_001FEE00(cDataManager *self, int kind);  /* slot index of kind, or -1 */
extern int func_001FEEA0(cDataManager *self);            /* index of a free slot, or -1 */
extern int cDataManager_isLoaded(cDataManager *self, int kind);
extern int cDataManager_isUnload(cDataManager *self, int kind); /* 1 unless a slot of kind is in a state other than SLOT_STATE_IDLE */
extern void cDataManager_resetKind(cDataManager *self, int kind, int arg);
extern void *cDataManager_useDataAddress(cDataManager *self, int kind); /* load address of kind, one more use counted */
extern void *cDataManager_loadWait(cDataManager *self, int kind, void *buf, int keep); /* load address of kind, loaded first if needed */

/* Queue data id on the slot of kind, with its companions, and wait until it is ready. Bit 0 of
 * flags picks the alternate id a few ids have (001feaa0.c). */
extern void cDataManager_loadSeWait(cDataManager *self, int kind, int id, int flags);

/* Step every slot; one that is then idle and lists CDATA_REF_FFFE has that entry emptied and its
 * kind taken out of the lists of the slots that hold data. A slot whose last entry that was has
 * its use count cleared and is reset. */
extern void func_001FE748(cDataManager *self);

/* Reset every slot of self. */
void cDataManager_clear(cDataManager *self);

extern cDataManager D_005864E0;
extern cDataManager D_00580D20;

/* Pin buf, of the given kind, in the cache (001fe530.c). */
int cDataManager_addPinnedData(cDataManager *self, int kind, void *buf);
/* What the offset word at off of the pack at address v points at. The integer sum gives retail's
 * operand order (0x207F3C, 0x28CF30); (void *): cDataManager_addPinnedData takes a pointer. */
#define PACK_DATA(v, off)  ((void *)(*(int *)((v) + (off)) + (v)))
#endif
