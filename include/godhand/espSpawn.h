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

#define ESP_SPAWN_STRIDE      0x2F0
#define ESP_SPAWN_NO_OWNER    -1      /* lock: no owner needed */
#define ESP_SPAWN_LOCK_OWNER  -4      /* lock: the owner must be gone */

/* A spawn record. */
typedef struct espSpawn {
    char unk000[0xBE];
    signed char lock;                   /* 0x0BE */
    char unk0BF[0x128 - 0xBF];
    unsigned char kind;                 /* 0x128 emitter kind to pull from the pool */
    char unk129[0x136 - 0x129];
    unsigned char group;                /* 0x136 matches cEffectParam.unk74 */
    char unk137[0x2A0 - 0x137];
    unsigned int eventId;               /* 0x2A0 packed id of the event object */
    char unk2A4[ESP_SPAWN_STRIDE - 0x2A4];
} espSpawn;
typedef char espSpawn_size_check[sizeof(espSpawn) == ESP_SPAWN_STRIDE ? 1 : -1];

/* The head of an effect's EST data (func_00306030); its spawn records follow. */
typedef struct estHeader {
    int magic;                          /* 0x00 EST_MAGIC */
    int num;                            /* 0x04 number of records */
    char unk08[8];
} estHeader;
typedef char estHeader_size_check[sizeof(estHeader) == 0x10 ? 1 : -1];

/* A pooled emitter as func_003066D0 sees it: only the start method. */
typedef struct espSpawnVt {
    char unk00[0x18];
    short startDelta;                   /* 0x18 */
    short pad1A;
    int (*start)(void *self);           /* 0x1C */
} espSpawnVt;
typedef struct espPooled {
    char unk00[0xF0];
    espSpawnVt *vt;                     /* 0xF0 */
} espPooled;

/* Start the records of recs[0..num-1] whose group is param's unk74 (0 without
 * param). With EFFECT_PARAM_EVENT_OWNER in param's flags, each record's event
 * object stands in for owner. Returns 0 at the first record that has no owner
 * and needs one, finds no free emitter or fails to start; otherwise 1. */
int func_003066D0(int num, espSpawn *recs, cObj *owner, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id);

#endif
