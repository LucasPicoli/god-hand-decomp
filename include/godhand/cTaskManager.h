/* include/godhand/cTaskManager.h - cTaskManager, the pool of task threads.
 *
 * works points at an array of 0x58-byte task records (cTaskWork). The
 * manager asks its virtual allocator (entry 2 of the table at 0x30, a g++
 * 2.x delta/index/pfn entry) for a free record index, starts the task in
 * it, then calls func_002D5440 to finish the bookkeeping. -1 means the pool
 * is full. Offsets are exact; unknown spans stay unkNNN.
 */
#ifndef GODHAND_CTASKMANAGER_H
#define GODHAND_CTASKMANAGER_H

#define TASKMGR_WORK_SIZE   0x58
#define TASKMGR_NONE        (-1)

typedef struct cTaskManagerVt {
    char unk00[0x10];
    short allocDelta;           /* 0x10 this adjustment for allocSlot */
    short allocIndex;           /* 0x12 */
    int (*allocSlot)(void *self, int arg);  /* 0x14 returns a free index or -1 */
} cTaskManagerVt;

typedef struct cTaskManager {
    char *works;                /* 0x00 array of TASKMGR_WORK_SIZE records */
    struct cTaskWork *cur;      /* 0x04 the record of the running task */
    int curNo;                  /* 0x08 its index, TASKMGR_NONE when idle */
    unsigned short count;       /* 0x0C number of records in works */
    char unk0E[0x1E];
    int flags;                  /* 0x2C set at init; the owner keeps its own bits here */
    cTaskManagerVt *vt;         /* 0x30 */
} cTaskManager;                 /* 0x34 */

extern cTaskManager D_00752C00;  /* the game's task manager */

/* Start fn in a free record of self (retail execute__12cTaskManagerRFv_vi); pri goes to the
 * allocator. Returns the record's index, TASKMGR_NONE when the pool is full. */
int cTaskManager_execute(cTaskManager *self, void (*fn)(void), int pri);

/* Copy the running task's attr into record index's attr; nothing when no
 * task runs or index is TASKMGR_NONE. */
void func_002D5440(cTaskManager *self, int index);

/* Visit every task record: make it the current one and run the step for each whose attr bits
 * cover the manager's flags. */
void cTaskManager_runAllMatching(cTaskManager *self);

#endif
