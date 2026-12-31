/* include/godhand/espSpawn.h - the effect spawn request table (0x3066D0).
 *
 * SetEffect finds an effect's table and func_003066D0 walks its spawn
 * records, 0x2F0 bytes each, for the ones that match the caller. For each
 * match it takes an emitter from the pool (func_00300458), lets
 * func_00303A30 set it up and runs the emitter's start method. A failed
 * setup returns the emitter to the pool and ends the walk with 0.
 *
 * Field names are ours, from the one function that walks the table.
 */
#ifndef GODHAND_ESPSPAWN_H
#define GODHAND_ESPSPAWN_H

#include "godhand/cObjBase.h"         /* cObj, cEffectParam */
#include "godhand/espSys.h"           /* espSpawn */

#define ESP_SPAWN_NO_OWNER    -1      /* lock: no owner needed */
#define ESP_SPAWN_LOCK_OWNER  -4      /* lock: the owner must be gone */

/* What follows the magic word of an effect's EST data; the spawn records follow it. */
typedef struct estBody {
    int num;                            /* 0x00 number of records */
    char unk04[8];
} estBody;                              /* 0x0C */

/* The head of an effect's EST data (func_00306030). */
typedef struct estHeader {
    int magic;                          /* 0x00 EST_MAGIC */
    estBody body;                       /* 0x04 */
} estHeader;
typedef char estHeader_size_check[sizeof(estHeader) == 0x10 ? 1 : -1];

/* An emitter's method table as func_003066D0 sees it: only the start method. */
typedef struct espSpawnVt {
    char unk00[0x18];
    short startDelta;                   /* 0x18 */
    short pad1A;
    int (*start)(void *self);           /* 0x1C */
} espSpawnVt;

/* The event object of that packed id, 0 when there is none (001f7cc8.c). */
cObj *getEventObjPtr(unsigned int id);
/* Take an emitter of that kind from the pool; 0 when none is free. Assembly. */
espEmitter *func_00300458(int kind);
/* Set the emitter up for one record; 0 when the part it asks for doesn't exist (00303a30.cc). */
int func_00303A30(espEmitter *h, espSpawn *rec, cObj *obj, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id);
/* Return an emitter to the pool (002909b8.c). */
void func_003005D8(espEmitter *h);

/* Start the records of recs[0..num-1] whose group is param's unk74 (0 without
 * param). With EFFECT_PARAM_EVENT_OWNER in param's flags, each record's event
 * object stands in for owner. Returns 0 at the first record that has no owner
 * and needs one, finds no free emitter or fails to start; otherwise 1. */
int func_003066D0(unsigned int num, espSpawn *recs, cObj *owner, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id);

#endif
