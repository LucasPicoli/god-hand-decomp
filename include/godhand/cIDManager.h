/* include/godhand/cIDManager.h - the resource id manager.
 *
 * cIDManager holds three things in one big object:
 *   - a table of resource pairs, 8 bytes per slot, filled by setIDData;
 *   - a queue of up to 100 pending jobs, 0x10 bytes each, with a counter at
 *     0x740;
 *   - a pool of 0xAC-byte buffers at 0x744, handed out in runs from a cursor
 *     at 0x1B544. The pool holds 0x280 buffers at most.
 * Each queued job remembers the run it took, so the last run can be given
 * back.
 *
 * Method names come from the retail symbol table. Field names are ours, taken
 * from the methods that read and write them. Offsets are exact.
 */
#ifndef GODHAND_CIDMANAGER_H
#define GODHAND_CIDMANAGER_H

#define CIDMGR_POOL_MAX    0x280        /* buffers in the pool */
#define CIDMGR_BUF_SIZE    0xAC         /* bytes per buffer */
#define CIDMGR_JOB_MAX     100

/* Callers clear a pair tex first, then data: gcc emits the two stores reversed, data (+0) first as retail. */
typedef struct cIDPair {
    void *data;                         /* 0x0 first lookup result */
    void *tex;                          /* 0x4 second lookup result */
} cIDPair;

typedef struct cIDJob {
    int tag;                            /* 0x00 caller key, matched on give-back */
    int arg;                            /* 0x04 */
    void *buf;                          /* 0x08 first buffer of the run */
    signed char bufNum;                 /* 0x0C buffers in the run */
    unsigned char active;               /* 0x0D */
    char pad0E[2];
} cIDJob;                               /* 0x10 */

typedef struct cIDManager {
    cIDPair pair[0x20];                 /* 0x000 indexed by slot */
    cIDJob job[CIDMGR_JOB_MAX];         /* 0x100 */
    int jobNum;                         /* 0x740 */
    char pool[0x1AE00];                 /* 0x744 */
    int poolUsed;                       /* 0x1B544 buffers handed out */
} cIDManager;

extern char D_0044AF70[];               /* name table SearchData looks in */
extern void *SearchData(void *name, void *table, int which);

/* The manager the id displays work through: D_003C2384 points at the word
 * that holds it (0x5E68F8); func_002A5BB8 and func_0030D358 store
 * D_003C2388 there (0x2A5C68, 0x30D510). */
extern cIDManager **D_003C2384;
/* The system's own manager, the object at 0x5CB3B0. */
extern cIDManager *D_003C2388;

/* Look the resource name up twice and keep both results in pair[slot]. */
void cIDManager_setIDData(cIDManager *self, int slot, unsigned int *name);
/* Write the file name for language lang (-1: the current one) into out:
 * name formatted with that language's pattern if the file exists on the
 * disc, else with language 0's; 1 if the localised file exists. self is
 * not read. */
int cIDManager_getLocalFileName(cIDManager *self, char *out, char *name, signed char lang);
/* Address of entry idx in pair[slot].tex; entry 2 of the default table
 * (D_007479F4) for slot 0x21, idx 0, or a missing or short table, and 0 for
 * an empty entry. */
void *cIDManager_getTexAddr(cIDManager *self, int slot, unsigned int idx);
/* cIDManager_getTexAddr of pair 1. */
void *cIDManager_getTexAddr_2ACE28(cIDManager *self, unsigned int idx);
/* Take a run of n pool buffers, clear it, and queue a job that owns it;
 * 0 when n is 0 or fewer than n buffers are left. */
void *cIDManager_allocBufRun(cIDManager *self, int n, int tag, int arg);
/* Give back the last run handed out if it is buf and its job was queued under tag; 1 when it
 * was. arg is not read. */
int func_002ACF30(cIDManager *self, void *buf, int tag, int arg);
/* Empty the job queue and the buffer pool, clear the pairs
 * (func_002ACCD8) and look data up into pair 1. */
void cIDManager_systemInit(cIDManager *self, unsigned int *data);
/* Address of entry n in pair[slot].data; 0 for slot 0x21,
 * n 0, a missing or short table, or an empty entry. */
void *func_002ACD78(cIDManager *self, int slot, unsigned int n);

/* Cut the job queue back to its leading tag-1 jobs; 0, with nothing changed, when the pool is
 * empty or a tag-1 job follows another tag (002ad108.c). */
int func_002AD108(cIDManager *self);

#endif
