/* include/godhand/cWorldLight.h - the world lighting object.
 *
 * cWorldLight holds the lights of one stage: up to 256 light records of
 * 0x70 bytes starting at +0x80, a live count at +0x78, and a second block
 * of 0x30 small records at +0x7080. A far sub-block starting at +0x15D00 (presets, slots, area tables)
 * holds the fade and fog state. A free light slot has state 0xFF.
 *
 * Method names are the game's own, from the retail symbol table. Field
 * names are ours, taken from the methods that read and write them. Offsets
 * are exact: every body that uses this header builds byte-identical to
 * retail. A field we cannot name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CWORLDLIGHT_H
#define GODHAND_CWORLDLIGHT_H

#include "godhand/cVecType.h"
#include "godhand/cArea.h"

#define WORLDLIGHT_LIGHT_NUM   256
#define WORLDLIGHT_LIGHT_FREE  0xFF      /* state of an unused slot */
#define WORLDLIGHT_LIGHT_ANIM  0x100000  /* cWorldLightRec.flags: animated each frame (0x2D7CC0) */
#define WORLDLIGHT_EXTRA_NUM   0x30
#define WORLDLIGHT_PRESET_NUM  8

/* cWorldLight.flags */
#define WORLDLIGHT_FLAG_FADING   0x10    /* a fade is running */
#define WORLDLIGHT_FLAG_FADED    0x20    /* last fade finished */

/* cWorldLightRec.owner indices */
#define WORLDLIGHT_OWNER_IDX     0       /* index into the owner's list */
#define WORLDLIGHT_OWNER_USE     1       /* nonzero: key comes from the owner */

typedef struct cWorldLightRec {
    unsigned short state;               /* 0x00 0xFF = free */
    unsigned short id;                  /* 0x02 */
    int unk04;
    int unk08[2];
    float v10[4];                       /* 0x10 */
    float v20[4];                       /* 0x20 */
    float v30[4];                       /* 0x30 */
    float f40;
    float f44;
    float f48;
    int owner[2];                       /* 0x4C WORLDLIGHT_OWNER_*; copied as one array member */
    int key;                            /* 0x54 owner key */
    unsigned int flags;                 /* 0x58 */
    unsigned short f5C;                 /* 0x5C half float: animation speed, degrees a frame */
    unsigned short f5E;                 /* 0x5E animation value, in hundredths */
    unsigned char f60;                  /* 0x60 1: speed and value vary at random */
    unsigned char f61;                  /* 0x61 random range of f5E */
    unsigned short f62;                 /* 0x62 half float: random range of f5C */
    int unk64[3];
} __attribute__((aligned(16))) cWorldLightRec; /* 0x70 */

/* Byte blobs that the game copies as plain structs (unaligned word moves). */
typedef struct { unsigned char b[4]; } cWorldLightBlob4;

/* First 16 bytes of the object: sky colour, then settings copied as words. */
typedef union cWorldLightHead {
    cWorldLightBlob4 w[4];
    unsigned char b[16];                /* b[0..2] = sky colour r, g, b */
} cWorldLightHead;

/* The object the lights are attached to (returned by
 * Getplayer): a list of owner handles. */
typedef struct cWorldLightOwner {
    char unk00[0x278];
    int *list;                          /* 0x278 owner keys */
    char unk27C[0x38];
    unsigned char listNum;              /* 0x2B4 */
} cWorldLightOwner;

/* Table behind cWorldLight.areaTbl and tbl: a count, then 0x50-byte entries. */
typedef struct cWorldLightTblEnt {
    char unk00[2];
    unsigned char id;                   /* 0x02 */
    char unk03;
    float value;                        /* 0x04 */
    char unk08[0x20 - 0x08];
    cArea area;                         /* 0x20 */
} cWorldLightTblEnt;                    /* 0x50 */

typedef struct cWorldLightTbl {
    unsigned int num;                   /* 0x00 */
    char unk04[0xC];
    cWorldLightTblEnt ent[1];           /* 0x10 */
} cWorldLightTbl;

/* A slot table: the count of entries, then one 0x10-byte entry per area: the
 * fog colour and range for that area, and the area id, compared against the
 * matching areaTbl entry's id. The caller (the jal at 0x2D76B8) moves fogNear, fogFar
 * and fogColor 4% of the way toward the entry on each call. */
typedef struct cWorldLightSlotEnt {
    unsigned char color[3];             /* 0x00 r, g, b */
    char unk03;
    float fogNear;                      /* 0x04 */
    float fogFar;                       /* 0x08 */
    int id;                             /* 0x0C */
} cWorldLightSlotEnt;                   /* 0x10 */
typedef char cWorldLightSlotEnt_size_check[sizeof(cWorldLightSlotEnt) == 0x10 ? 1 : -1];

typedef struct cWorldLightSlot {
    unsigned int num;                   /* 0x00 */
    cWorldLightSlotEnt ent[1];          /* 0x04 */
} cWorldLightSlot;
typedef char cWorldLightSlot_ent_check[(int)&((cWorldLightSlot *)0)->ent == 0x04 ? 1 : -1];

/* One animated light's own state, which cWorldLight_Move updates (0x2D7CE0 to 0x2D7DF8). */
typedef struct cWorldLightExtra {
    float speedTo;                      /* 0x00 speed moves 5% of the way here each frame */
    float speed;                        /* 0x04 degrees a frame, added to phase */
    float valueTo;                      /* 0x08 as speedTo, for value */
    float value;                        /* 0x0C */
    unsigned char phase;                /* 0x10 256 a turn */
    unsigned char unk11;
    unsigned char timer;                /* 0x12 frames until the next speedTo and valueTo */
    unsigned char unk13;
} cWorldLightExtra;                     /* 0x14 */

/* One stage light preset (table D_0061A400, 0x80 bytes each). It holds the
 * same settings as the first 0x78 bytes of cWorldLight, packed differently,
 * plus a pointer to its own light array.
 * It is aligned because retail adds the array's offset after the stage's address and i * 0x80
 * (0x2D6B04, 0x2D6B08), and the compiler does that only for an aligned record. */
typedef struct __attribute__((aligned(16))) cWorldLightPreset {
    float v30[3];                       /* 0x00 */
    float pad0C;
    float ambient[3];                   /* 0x10 */
    float pad1C;
    float v50[3];                       /* 0x20 */
    float pad2C;
    cWorldLightHead head;               /* 0x30 sky colour in head.b[0..2] */
    float f10[6];                       /* 0x40 */
    cWorldLightBlob4 b60;               /* 0x58 */
    float f64;                          /* 0x5C */
    float f68;                          /* 0x60 */
    cWorldLightBlob4 b6C;               /* 0x64 */
    float f70;                          /* 0x68 */
    float f74;                          /* 0x6C */
    int lightNum;                       /* 0x70 */
    cWorldLightRec *lights;             /* 0x74 */
    char pad78[8];
} cWorldLightPreset;                    /* 0x80 */

#define WORLDLIGHT_SETTINGS_SIZE 0x70   /* bytes of cWorldLightPreset before lightNum */
#define WORLDLIGHT_SLOT_ENT_NUM  16     /* entries of a slot table in the light file (0x2D6BE8) */

/* The part of cWorldLight that the room pack's light file fills (LightData_Load): the file's tag,
 * then its presets and the fog table of each. */
typedef struct cWorldLightStage {
    cWorldLightBlob4 tag;               /* 0x000 the file's first four bytes (0x2D6AC8) */
    char unk004[0xC];
    cWorldLightPreset preset[WORLDLIGHT_PRESET_NUM]; /* 0x010 (0x2D6B08) */
    cWorldLightSlot *slot[WORLDLIGHT_PRESET_NUM]; /* 0x410 (0x2D6BE4) */
} cWorldLightStage;                     /* 0x430 */

typedef struct cWorldLight {
    cWorldLightHead head;               /* 0x00 */
    float f10[6];                       /* 0x10 */
    char pad28[8];
    float v30[4];                       /* 0x30 */
    float ambient[4];                   /* 0x40 rgb */
    float v50[4];                       /* 0x50 */
    cWorldLightBlob4 b60;
    float f64;
    float f68;
    cWorldLightBlob4 b6C;
    float f70;
    float f74;
    int lightNum;                       /* 0x078 live records in light[] */
    int unk7C;
    cWorldLightRec light[WORLDLIGHT_LIGHT_NUM]; /* 0x080 */
    cWorldLightExtra extra[WORLDLIGHT_EXTRA_NUM]; /* 0x7080 */
    int extraNum;                       /* 0x7440 */
    char unk7444[0xE8A0 - 0x7444];
    char backup[0x7444];                /* 0xE8A0 copy of 0x00..0x7443 */
    char unk15CE4[0x15CF0 - 0x15CE4];
    cWorldLightStage stage;             /* 0x15CF0 presets (D_0061A400) and their fog tables */
    cWorldLightTbl *areaTbl;            /* 0x16120 area check table */
    int areaId;                         /* 0x16124 */
    int areaIdPrev;                     /* 0x16128 */
    int areaIdx;                        /* 0x1612C */
    cWorldLightTbl *tbl;                /* 0x16130 */
    int unk16134;
    int unk16138;
    int unk1613C;
    int unk16140;
    int unk16144;
    int unk16148;
    int unk1614C;
    float fogNear;                      /* 0x16150 */
    float fogFar;                       /* 0x16154 */
    float fogColor[3];                  /* 0x16158 r, g, b in 0..255 */
    char unk16164[4];
    unsigned char fadeSlot;             /* 0x16168 preset index being faded to */
    char unk16169[3];
    float fadeT;                        /* 0x1616C 1.0 once the fade is done */
    signed char gaibuFrames;            /* 0x16170 outside-light countdown */
    unsigned char presetOrder[WORLDLIGHT_PRESET_NUM]; /* 0x16171 set to 0..7 when the stage data loads */
    char unk16179[0x16194 - 0x16179];
    int unk16194;                       /* 0x16194 */
    char unk16198[4];
    unsigned char unk1619C;             /* 0x1619C */
    char unk1619D[3];
    float lightDir[3][4];               /* 0x161A0 three light directions */
    float lightCol[3][4];               /* 0x161D0 their colours */
    char unk16200[0x16280 - 0x16200];
    short fadeFrame;                    /* 0x16280 */
    short fadeFrames;                   /* 0x16282 length of the fade */
    unsigned int flags;                 /* 0x16284 */
    int unk16288;
} cWorldLight;

/* Offset of a field from the start of cWorldLight. Fields past 0x10000 are
 * written as a 0x10000 base plus the rest where retail forms the base once. */
#define WORLDLIGHT_OFFSET(field) ((int)&((cWorldLight *)0)->field)
typedef char cWorldLight_lightDir_check[WORLDLIGHT_OFFSET(lightDir) == 0x161A0 ? 1 : -1];
#define WORLDLIGHT_FAR_BASE      0x10000

/* Access a field as a bare `T` at its offset. Retail's scheduler treats
 * such an access differently from a struct member access; use it only where
 * the typed spelling changes the emitted order. */
#define WORLDLIGHT_FAR_FIELD(far, T, field) \
    (*(T *)((char *)(far) + (WORLDLIGHT_OFFSET(field) - WORLDLIGHT_FAR_BASE)))
#define WORLDLIGHT_RAW(self, T, field) \
    (*(T *)((char *)(self) + WORLDLIGHT_OFFSET(field)))

/* Copies the xyz of a vector unless both are the same vector. */
static __inline__ void cWorldLight_CopyVec3(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

/* Copies one light record field by field. */
static __inline__ void cWorldLight_CopyRec(cWorldLightRec *d, cWorldLightRec *s)
{
    int *dp;
    int *sp;
    int n;

    d->state = s->state;
    d->id = s->id;
    d->unk04 = s->unk04;
    cWorldLight_CopyVec3(d->v10, s->v10);
    cWorldLight_CopyVec3(d->v20, s->v20);
    cWorldLight_CopyVec3(d->v30, s->v30);
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    dp = d->owner;
    n = 1;
    sp = s->owner;
    do {
        *dp = *sp;
        sp++;
        dp++;
    } while (--n != -1);
    d->key = s->key;
    d->flags = s->flags;
    d->f5C = s->f5C;
    d->f5E = s->f5E;
    d->f60 = s->f60;
    d->f61 = s->f61;
    d->f62 = s->f62;
}

extern cWorldLight D_00604700;          /* the world light */

/* A light id from 0xFFFF down; 0 when it finds none (001ae630.c). */
unsigned int func_002D93E8(cWorldLight *self);

/* Add a copy of src to the live lights; 0 when src is unused (id 0) or all are taken. */
int cWorldLight_Set_LightData(cWorldLight *self, cWorldLightRec *src);
/* Take the light with this id and key out of the live lights (0012e990.c). */
void cWorldLight_Del_LightData(cWorldLight *self, unsigned short id, int key);
void cWorldLight_savePreset(cWorldLight *self, cWorldLightPreset *dst, cWorldLight *src);
/* The current slot's fog entry for self->areaId (see 002d8eb0.c); 0 when
 * there is none. */
cWorldLightSlotEnt *cWorldLight_getAreaFog(cWorldLight *self);
/* Reset the world light: save the settings to the backup copy, clear all
 * lights, set the ambient colour and add one default light. */
void func_002D9778(cWorldLight *self);
/* The per-frame update: the player's and each object's light area, the fog, timed lights, the
 * fade to another preset and the animated lights (002d7560.cc). */
void cWorldLight_Move(cWorldLight *self);
/* Nonzero when objects with this actor id get a light area (001f6fa8.c). */
int func_002D74B8(int id);
/* Move the world light a step t (0..1) of the way to preset slot (002d8c60.c). */
void func_002D8C60(cWorldLight *self, int slot, float t);
int cWorldLight_Get_LightNum(cWorldLight *self);
cWorldLightRec *cWorldLight_Get_LightData(cWorldLight *self, int idx);
cWorldLightExtra *cWorldLight_getExtra(cWorldLight *self, int idx);
/* The fog colour, each channel 0 when negative, packed into *fogcol, and the fog level at
 * depth, 255 (no fog) at fogNear and 0 at fogFar, in lightMtx[1].w. lightMtx is the four rows
 * of a light matrix, the one func_002D8008 takes (002d8070.c). */
void func_002D8070(cWorldLight *self, cVec *lightMtx, unsigned long *fogcol, float depth);
/* The fog colour packed into *fogcol as func_002D8070 does, and that level's offset and slope
 * over depth in lightMtx[0].w and lightMtx[1].w (002d81a0.c). */
void func_002D81A0(cWorldLight *self, cVec *lightMtx, unsigned long *fogcol);

/* Clear every light and free the lights each preset still owns (002d73e0.c). */
void func_002D73E0(cWorldLight *self);

/* Set the world light from preset no (assembly). */
int cWorldLight_Light_curent_set(cWorldLight *self, int no);
/* Set the lights from preset slot (002d8a10.c). */
cWorldLightPreset *cWorldLight_loadPreset(cWorldLight *self, int slot);
/* Fade to preset slot over frames frames; nothing while a fade is running (00201098.c). */
void cWorldLight_startFade(cWorldLight *self, int slot, short frames);

/* Fill stage from the room pack's light file; 1 when all presets are loaded (002d6a60.c). */
int LightData_Load(cWorldLightStage *stage);
/* Reset the lights (002d6f40.c). */
void func_002D6F40(cWorldLight *self);

/* Add the three lights of the Satan fight; key is the owner key they carry. */
void cWorldLight_Init_SatanLight(cWorldLight *self, int key);

#endif
