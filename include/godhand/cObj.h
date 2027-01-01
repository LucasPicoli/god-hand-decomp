/* include/godhand/cObj.h - the actor record: a model plus an id and a state machine.
 *
 * cObj derives from cModel. It adds the actor id, the data pack the actor
 * was built from and the four state bytes that the move code writes together.
 * cObjBase and cOmBase derive from cObj. This header names the cObj fields
 * and repeats the cModel record in front of them (see cModel.h).
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_COBJ_H
#define GODHAND_COBJ_H

#include "godhand/cModel.h"

/* Bits of cObj.actorGroup (0x2D0): one per range of actor ids, set by setId. */
#define COBJ_GROUP_PLAYER   0x80000000  /* ids 0x100..0x1FE */
#define COBJ_GROUP_2        0x40000000  /* ids 0x200..0x2FF */
#define COBJ_GROUP_3        0x20000000  /* ids 0x300..0x4FF */
#define COBJ_GROUP_4        0x10000000  /* ids 0x500..0x5FF */
#define COBJ_GROUP_5        0x00800000  /* ids 0x600..0x6FF */

/* cObj.actorId (0x2FE) of the player. */
#define ACTOR_PLAYER        0x100

/* Bits of cModel.objFlags (0x250) that cObj itself sets. */
#define COBJ_F_SUSPEND      0x8000      /* the actor is suspended */
#define COBJ_F_PACK_LOADED  0x2000000   /* the factory loaded the pack itself instead of finding it cached */
#define COBJ_F_MOVED        0x200000    /* ObjTrans sets it on every object it keeps (0x30F80C) */
#define COBJ_F_SLOT3        0x80000     /* ObjTrans calls vtable slot 3, not slot 2 (0x30F810) */
/* Bits of a released object (bit 0x80000000) that func_0030F8B0 and ObjTrans step it out with. */
#define COBJ_F_REMOVE       0x20000000  /* delete it on this pass (0x30F900) */
#define COBJ_F_REMOVE_NEXT  0x40000000  /* set COBJ_F_REMOVE on this pass (0x30FA3C) */

#define COBJ_FIELDS \
    CMODEL_FIELDS \
    char unk2E4[0xC]; \
    unsigned int unk2F0;                /* 0x2F0 MoveObj clears the low two bits after each move; setPlayerPos sets bit 0 of the object the player links at 0x68C; on a cObjSimple bit 0 resets the swing each frame */ \
    unsigned char mode;                 /* 0x2F4 0x2F4..0x2F7 are the four state bytes the move code writes together */ \
    unsigned char phase;                /* 0x2F5 */ \
    unsigned char step;                 /* 0x2F6 */ \
    unsigned char stepArg;              /* 0x2F7 */ \
    int unk2F8;                         /* 0x2F8 a stage object's index (0x31D504) */ \
    unsigned char unk2FC;               /* 0x2FC low 3 bits are compared with D_007476B0 */ \
    unsigned char unk2FD;               /* 0x2FD a stage object's cMeshInfo.layer (0x31D510) */ \
    unsigned short actorId;             /* 0x2FE actor type id, 0x100..0x1FE is the player range */ \
    unsigned short createId;            /* 0x300 the id the factory built the actor for */ \
    char unk302[0x2]; \
    char *pack;                         /* 0x304 the data pack: offset tables read as pack + pack[N] */ \
    char unk308[0x8];

struct cObj {
    COBJ_FIELDS
};                                      /* 0x310 */

/* As in cModel.h: a TU that defines or declares the constructor cObj defines
 * COBJ_NO_TYPEDEF before this include and writes struct cObj. */
#ifndef COBJ_NO_TYPEDEF
typedef struct cObj cObj;
#endif

typedef char cObj_size_check[(sizeof(struct cObj) == 0x310) ? 1 : -1];

/* The address an offset word of the data pack points at: the word at
 * pack + off holds its offset from the pack. obj is any record with the cObj
 * fields. */
#define COBJ_PACK_ENTRY(obj, off) \
    (*(int *)((obj)->pack + (off)) + (int)(obj)->pack)

extern void cObj_setId(struct cObj *self, int id);
extern void delObj(void *a0);
/* Release obj (retail ReleaseObj__FP4cObj): unless it is 0 or already released (objFlags
 * bit 0x80000000), detach its sounds, call its Release (vtable entry 9, 0x48) and set
 * objFlags bits 0x80000000 and 2. */
void ReleaseObj(struct cObj *obj);
/* Methods on records with the cObj fields, typed as they are defined (00319cc0.c,
 * 00319e00.c, 0031d2f8.c, 0031a0b8.c, 0015b0c0.c). */
void func_00319CC0(void *self, int value);
void func_00319E00(void *a0);
void func_0031D2F8(cModel *model, int idx);
void func_0031A0B8(void *a0, unsigned int a1);
void func_0031A088(char *a0, unsigned int a1);
/* Sets the enemy's step to 2 when it is idle in phase 8 (001bd178.c). */
void func_002896B0(cObj *p);

/* Whether the actor id of obj lies in [lo, hi), as a long flag. The retail
 * range tests build the flag with a branch and a copy, then mask it with 0xFF
 * where it is tested: write `if (cObj_idInRange(obj, lo, hi) & 0xFF)`. */
static __inline__ long cObj_idInRange(const struct cObj *obj, int lo, int hi)
{
    int id = obj->actorId;
    long in = 0;

    if (id >= lo) {
        int below = id < hi;

        in = below;
    }
    return in;
}

#endif
