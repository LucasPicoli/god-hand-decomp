/* include/godhand/cGameObj.h - cGameObj, the base of every moving game object.
 *
 * cGameObj derives from cObjBase and is the base class of the player, the
 * enemies (through cEmBase), the cOm* map objects (through cOmBase) and the
 * NPCs. It adds a screen-clip flag word, a stored position with a wait byte,
 * the object's name, the damage state and the speed rate. Its subclasses
 * spell it as CGAMEOBJ_FIELDS at the front of their own records.
 *
 * The span of cGameObj in the retail ELF also holds an instantiated STL
 * sort (heap and insertion sort) over 8-byte {id, key} entries, which
 * the object code uses to order targets by distance. Those entries and
 * their order are declared here too.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CGAMEOBJ_H
#define GODHAND_CGAMEOBJ_H

#include "godhand/cObjBase.h"

struct SET_EM_DATA;

/* Bits of cGameObj.scrFlags (0x5A0). */
#define GAMEOBJ_SCR_CLIP     0x01       /* cut off by the screen frustum */
#define GAMEOBJ_SCR_BEHIND   0x02       /* behind the camera */
#define GAMEOBJ_SCR_NOSCRCOLL 0x04      /* screen collision off (cEmWrap::setScrCollEnable) */
#define GAMEOBJ_SCR_NOSCRCOLL_BIT 2     /* bit number of GAMEOBJ_SCR_NOSCRCOLL (0x132DF8) */
#define GAMEOBJ_SCR_SUSPEND  0x08       /* set by setSuspend(1) */

/* Bits of cGameObj.seqFlags (0x3AC). These names are still under review:
 * nothing yet shows what bits 1 and 2 mean. */
#define GAMEOBJ_MOTION_END   0x01
#define GAMEOBJ_MOTION_LOOP  0x02

/* Bits of cGameObj.objFlags (0x250). */
#define GAMEOBJ_OBJ_SEE_THROUGH 0x10u   /* drawn see-through, tint.w as its alpha, while it hides the player */
#define GAMEOBJ_OBJ_SUSPEND  0x8000     /* set by setSuspend(1) */
#define GAMEOBJ_OBJ_SKIP     0x80000000 /* set by ReleaseObj; the move loops skip the object (MCOBJ_FLAG_SKIP) */

/* The method table every game object points at (0x214). Each entry is a g++
 * 2.x delta (short) and function pointer. */
typedef struct cGameObjVt {
    char unk00[0x40];
    short initialDelta;                 /* 0x40 */
    short pad42;
    int (*initial)(void *self);         /* 0x44 run right after CreateObj; 0 when it fails ("model initial failed") */
    char unk48[0x50 - 0x48];
    short moveDelta;                    /* 0x50 */
    short pad52;
    void (*move)(void *self);           /* 0x54 the per-frame update MoveObj calls */
    short unk5CDelta;                   /* 0x58 */
    short pad5A;
    void (*unk5C)(void *self);          /* 0x5C called each frame while an enemy's mode is 4 */
    short setSuspendDelta;              /* 0x60 */
    short pad62;
    void (*setSuspend)(void *self, int flag); /* 0x64 cGameObj_setSuspend (D_0044AE28) */
    short getLockOnPosDelta;            /* 0x68 */
    short pad6A;
    cVec *(*getLockOnPos)(void *self);  /* 0x6C cGameObj_getLockOnPos in cGameObj's table */
    short setPosDelta;                  /* 0x70 */
    short pad72;
    void (*setPos)(void *self, cVec *pos); /* 0x74 cGameObj_setPos in cGameObj's table */
    short setRotDelta;                  /* 0x78 */
    short pad7A;
    void (*setRot)(void *self, cVec *rot); /* 0x7C cGameObj_setRot in cGameObj's table */
    short getPosDelta;                  /* 0x80 */
    short pad82;
    cVec *(*getPos)(void *self);        /* 0x84 the object's position: cGameObj_getPos in cGameObj's
                                         * table (0x44AEAC); getLockOnPos (0x2A93BC) and
                                         * getHitCheckPos (0x2A947C) both call it */
    short getRotDelta;                  /* 0x88 */
    short pad8A;
    cVec *(*getRot)(void *self);        /* 0x8C cGameObj_getRot in cGameObj's table (0x44AEB4) */
    char unk90[0xA8 - 0x90];
    short hitDelta;                     /* 0xA8 */
    short padAA;
    int (*hit)(void *self, int power, void *attacker, int a, int b); /* 0xAC */
    char unkB0[0xC0 - 0xB0];
    short canAngerDelta;                /* 0xC0 */
    short padC2;
    int (*canAnger)(void *self);        /* 0xC4 nonzero if the enemy can be angered */
    short ckTargetDelta;                /* 0xC8 */
    short padCA;
    int (*ckTarget)(void *self);        /* 0xCC nonzero: skip the height test of GetTargetNear */
    char unkD0[0xD8 - 0xD0];
    short startActionDelta;             /* 0xD8 */
    short padDA;
    void (*startAction)(void *self);    /* 0xDC cEmWrap_StartAction's method; func_002022D0 calls
                                         * it (0x204AE8) when setData.flags has bit 0x80000 */
} cGameObjVt;

/* One effect the object has started: the entries of its seqData effect
 * block, 0xC bytes each. */
#define GAMEOBJ_EFF_NONE      (-1)      /* cGameObjEffect.id of an unused entry */
#define GAMEOBJ_EFF_FLAG_FADE 0x02      /* cGameObjEffect.flags: kill with the fade-out mode */

typedef struct cGameObjEffect {
    int id;                             /* 0x0 effect number, GAMEOBJ_EFF_NONE if unused */
    char unk04[6];
    unsigned char flags;                /* 0xA */
    char unk0B;
} cGameObjEffect;                       /* 0xC */

/* cGameObj is cObjBase (COBJBASE_FIELDS, 0x000..0x4D0) plus its own fields:
 * the retail constructor (0x2A7338) calls cObjBase first, then writes only
 * 0x214, 0x4AC and 0x4D0 onward. That constructor is the function cGameObj,
 * so a TU that defines or calls it defines CGAMEOBJ_NO_TYPEDEF before this
 * include, writes struct cGameObj, and gets the constructor's prototype. */
#ifndef CGAMEOBJ_NO_TYPEDEF
typedef struct cGameObj cGameObj;
#else
struct cGameObj *cGameObj(struct cGameObj *self);
#endif
#define CGAMEOBJ_FIELDS \
    COBJBASE_FIELDS \
    int route[16];                      /* 0x4D0 numbers of the path points to walk to, which \
                                         * func_0031BE88 fills, 16 of them (0x2A77EC, 0x2A77F0); \
                                         * 0xFFFF ends it and is [0] after construction */ \
    float unk510;                       /* 0x510 0 after construction; cEm00 compares it with 8.0 */ \
    char unk514[0x520 - 0x514]; \
    cVec stored;                        /* 0x520 position remembered with storedWait (w is 1.0) */ \
    unsigned char storedWait;           /* 0x530 */ \
    signed char unk531;                 /* 0x531 -1 after construction */ \
    char unk532[0x538 - 0x532]; \
    long name;                          /* 0x538 object name, up to 8 chars packed low byte first */ \
    long modelHandle;                   /* 0x540 */ \
    short hpMax;                        /* 0x548 */ \
    short hp;                           /* 0x54A */ \
    float hitFlash;                     /* 0x54C counts down after a hit */ \
    cVec vel;                           /* 0x550 velocity, zeroed when the object is stopped */ \
    int dropItem;                       /* 0x560 item id it drops, 0xFFFF for the default drop, 0x9C3 for none */ \
    int emNo;                           /* 0x564 enemy number of an enemy */ \
    short unk568;                       /* 0x568 set when a hit lands; cEm00's end-of-motion code clears it and calls the hit method */ \
    short unk56A;                       /* 0x56A countdown beside unk568 */ \
    short unk56C;                       /* 0x56C variation, set to irand() & 3 and switched on */ \
    short unk56E;                       /* 0x56E frame countdown, started at 15, 30 or 60 and counted to 0 */ \
    short effNo;                        /* 0x570 one more effect to kill with the object, -1 if none */ \
    short pad572; \
    int effArg;                         /* 0x574 the mode to kill it with */ \
    char unk578[0x580 - 0x578]; \
    cVec unk580;                        /* 0x580 */ \
    cVec unk590;                        /* 0x590 */ \
    int scrFlags;                       /* 0x5A0 GAMEOBJ_SCR_* */ \
    short pathLine;                     /* 0x5A4 number of the nearest path line (0x2A7A0C) */ \
    char unk5A6[2]; \
    float speedRate;                    /* 0x5A8 1.0 normal, copied from the manager every frame */

struct cGameObj {
    CGAMEOBJ_FIELDS
};                                      /* 0x5B0: the longs at 0x538 make it 8-aligned */

/* cGameObj's own method table, which its constructor stores at 0x214. */
extern cVtEnt D_0044AE28[];

/* The destructor (retail _$_8cGameObj): put D_0044AE28 back, then run the
 * cObjBase part. flags is g++'s in-charge argument, passed on unchanged. */
void cGameObj__dtor(struct cGameObj *self, int flags);

/* The typed method table behind cGameObj's g++ vtable (0x214). */
static __inline__ cGameObjVt *cGameObj_vt(const struct cGameObj *self)
{
    return (cGameObjVt *)self->vtable;
}

/* The virtual getters of a cVec, called through the table. (char *): a delta is in bytes.
 * vGetPos calls getLockOnPos (0x6C) and vLockOn calls getPos (0x84). */
static __inline__ cVec *cGameObj_vGetPos(struct cGameObj *self)
{
    cGameObjVt *vt = cGameObj_vt(self);

    return vt->getLockOnPos((char *)self + vt->getLockOnPosDelta);
}

static __inline__ cVec *cGameObj_vLockOn(struct cGameObj *self)
{
    cGameObjVt *vt = cGameObj_vt(self);

    return vt->getPos((char *)self + vt->getPosDelta);
}

static __inline__ cVec *cGameObj_vGetRot(struct cGameObj *self)
{
    cGameObjVt *vt = cGameObj_vt(self);

    return vt->getRot((char *)self + vt->getRotDelta);
}

#define GAMEOBJ_OFFSET(field) ((int)&((struct cGameObj *)0)->field)
typedef char cGameObj_chk_mtx[GAMEOBJ_OFFSET(mtx) == 0x80 ? 1 : -1];
typedef char cGameObj_chk_pos[GAMEOBJ_OFFSET(pos) == 0xF0 ? 1 : -1];
typedef char cGameObj_chk_rot[GAMEOBJ_OFFSET(rot) == 0x100 ? 1 : -1];
typedef char cGameObj_chk_anim[GAMEOBJ_OFFSET(tint.w) == 0x24C ? 1 : -1];
typedef char cGameObj_chk_vt[GAMEOBJ_OFFSET(vtable) == 0x214 ? 1 : -1];
typedef char cGameObj_chk_step[GAMEOBJ_OFFSET(step) == 0x2F6 ? 1 : -1];
typedef char cGameObj_chk_posA[GAMEOBJ_OFFSET(posA) == 0x490 ? 1 : -1];
typedef char cGameObj_chk_stored[GAMEOBJ_OFFSET(stored) == 0x520 ? 1 : -1];
typedef char cGameObj_chk_motion[GAMEOBJ_OFFSET(seqFlags) == 0x3AC ? 1 : -1];
typedef char cGameObj_chk_hp[GAMEOBJ_OFFSET(hp) == 0x54A ? 1 : -1];
typedef char cGameObj_chk_kind[GAMEOBJ_OFFSET(kindName) == 0x4AC ? 1 : -1];
typedef char cGameObj_chk_emno[GAMEOBJ_OFFSET(emNo) == 0x564 ? 1 : -1];
typedef char cGameObj_chk_eff[GAMEOBJ_OFFSET(seqData) == 0x42C ? 1 : -1];
typedef char cGameObj_chk_56E[GAMEOBJ_OFFSET(unk56E) == 0x56E ? 1 : -1];
typedef char cGameObj_chk_effno[GAMEOBJ_OFFSET(effNo) == 0x570 ? 1 : -1];
typedef char cGameObj_chk_scr[GAMEOBJ_OFFSET(scrFlags) == 0x5A0 ? 1 : -1];
typedef char cGameObj_chk_scale[GAMEOBJ_OFFSET(scale) == 0x110 ? 1 : -1];
typedef char cGameObj_chk_child[GAMEOBJ_OFFSET(children) == 0x278 ? 1 : -1];
typedef char cGameObj_chk_childn[GAMEOBJ_OFFSET(partNum) == 0x2B4 ? 1 : -1];
typedef char cGameObj_chk_ik[GAMEOBJ_OFFSET(ik) == 0x448 ? 1 : -1];
typedef char cGameObj_chk_drop[GAMEOBJ_OFFSET(dropItem) == 0x560 ? 1 : -1];
typedef char cGameObj_chk_rate[GAMEOBJ_OFFSET(speedRate) == 0x5A8 ? 1 : -1];
typedef char cGameObj_chk_ground[GAMEOBJ_OFFSET(groundKind) == 0x474 ? 1 : -1];
typedef char cGameObj_chk_frame[GAMEOBJ_OFFSET(motionFrame) == 0x430 ? 1 : -1];
typedef char cGameObj_chk_name[GAMEOBJ_OFFSET(name) == 0x538 ? 1 : -1];
typedef char cGameObj_chk_size[sizeof(struct cGameObj) == 0x5B0 ? 1 : -1];
typedef char cGameObjVt_chk_setPos[(int)&((cGameObjVt *)0)->setPos == 0x74 ? 1 : -1];
typedef char cGameObjVt_chk_setRot[(int)&((cGameObjVt *)0)->setRot == 0x7C ? 1 : -1];
typedef char cGameObjVt_chk_getPos[(int)&((cGameObjVt *)0)->getPos == 0x84 ? 1 : -1];

/* The sort uses insertion sort alone below this many entries. */
#define GAMEOBJ_SORT_THRESHOLD 16

/* Whether the actor id of obj lies in [lo, hi), as a long flag. The retail
 * range tests build the flag with a branch and a copy, then mask it with 0xFF
 * where it is tested: write `if (cGameObj_idInRange(obj, lo, hi) & 0xFF)`. */
static __inline__ long cGameObj_idInRange(const struct cGameObj *obj, int lo, int hi)
{
    int id = obj->actorId;
    long in = 0;

    if (id >= lo) {
        int below = id < hi;

        in = below;
    }
    return in;
}

/* 1 when obj's actor id is 0x280 or above. A test through this helper gives a slti/xori pair. */
static __inline__ int cGameObj_actorIdFrom280(const struct cGameObj *obj)
{
    int id = obj->actorId;

    return id >= 0x280;
}

/* cOmBase_childAt for any game object: child number idx, or 0 when idx is out
 * of range. Writes the child count to *frame, a dead store that retail keeps
 * at the bottom of the stack frame. */
static __inline__ struct cParts *cGameObj_childAt(struct cGameObj *b, int *frame, int idx)
{
    int n;

    *frame = n = b->partNum;
    if (idx >= 0 && idx < n) {
        return b->children[idx];
    }
    return 0;
}

/* One entry of a sorted list: an id and the key it is ordered by. In func_002A7CD0 id is the
 * address of a path point and key its squared distance (0x2A7E04, 0x2A7E0C). */
typedef struct cGameObjSortEnt {
    int id;                             /* 0x0 */
    float key;                          /* 0x4 */
} cGameObjSortEnt;

/* The sort helpers' callers hand an entry over by value, packed into one
 * 64-bit register: id in the low word, key in the high word. The helpers
 * themselves declare the parameter as the struct. */
static __inline__ long cGameObjSortEnt_pack(const cGameObjSortEnt *e)
{
    return ((long)*(const unsigned int *)&e->key << 32) | (unsigned int)e->id;
}

/* Entry order of the sort: smaller key first. The helper returns a 0/1 byte
 * because that is the only spelling that keeps the compare as a materialised
 * flag the way the retail sort loops have it. */
static __inline__ unsigned char cGameObjSortEnt_less(const cGameObjSortEnt *a, const cGameObjSortEnt *b)
{
    return a->key < b->key;
}

extern void func_002831C8(struct cGameObj *self, unsigned int kind, unsigned char arg);
/* See-through fade: while self stands between the camera and the player, draw it see-through. ref is the
 * point to test, self's position when 0. */
void func_002A87E8(struct cGameObj *self, cVec *ref);

#define FX_KIND_NONE 0x4E2

/* 1 when kind names a valid effect slot (not FX_KIND_NONE). Load-bearing: its 3 callers in 0021fd50.c
 * get retail's xori 0x4E2 + beqz (0x221720, 0x222424, 0x222B68); a plain != gives li 1250 + beq, 6 words off. */
static __inline__ int fxKind_isSet(int kind)
{
    return kind != FX_KIND_NONE;
}

/* The object's speed rate scaled by the table entry for the game level (00138fc8.c). */
float cGameObj_getLevelSpeedScale(struct cGameObj *self);

/* cGameObj::SetTgtTurn: turn rot.y toward target by at most rate (scaled by
 * D_007479FC), through Turn_dest and Adjust_theta. */
void cGameObj_SetTgtTurn(struct cGameObj *self, const cVec *target, float rate);

/* Mode 0 and the given phase, step and step argument. */
static __inline__ void cGameObj_setState(struct cGameObj *self, unsigned char phase, unsigned char step, unsigned char arg)
{
    self->stepArg = arg;
    self->phase = phase;
    self->step = step;
    self->mode = 0;
}

/* The given mode, phase and step argument at step 0, stored in cEm00_setState's order, which
 * cGameObj_setState's isn't. */
static __inline__ void cGameObj_setPhase(struct cGameObj *self, int mode, int phase, int stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = 0;
    self->stepArg = stepArg;
}

/* 1 when nothing blocks the line from the enemy's eye to a point ahead of it;
 * 0 when something does, or for enemy numbers 0x220 to 0x222. */
int func_00273C38(struct cGameObj *self);
/* Puts out the first of the room's two bombs burning in a box around self; func_0010FF80 calls it
 * (0x11016C). */
void func_0012A3C0(struct cGameObj *self);
/* Clear mode, phase, step and the step argument (0x2F4..0x2F7). */
void func_00281260(unsigned char *p);
/* Mode 0, phase 2, step 0, step argument a1. */
void Obj2810_SetState_2_a1(char *a0, int a1);
/* Phase 3 at step 0, 2, 4 or 6 for kind 0 to 3 (an unknown kind gives step 0). */
void cGameObj_startPhase3(struct cGameObj *self, unsigned int kind, unsigned char arg);
/* Mode 0, phase 4, step 0, step argument 0. */
void Obj2810_ClearState_4(char *a0);
/* Mode 0, phase 5, step 0, step argument 0. */
void Obj2810_ClearState_5(char *a0);
/* Mode 0, phase 6, step 0, step argument 0. */
void Obj2810_ClearState_6(char *a0);
/* Phase 7 at step 0, 2 or 4 for mode 0 to 2 (another mode gives step 0). */
void func_00281368(unsigned char *p, int mode);
/* Mode 0, phase 8, step 0, step argument a1. */
void Obj2810_SetState_8_a1(char *a0, int a1);
/* Mode 0, phase 9, step 0, step argument a1. */
void Obj2810_SetState_9_a1(char *a0, int a1);
/* Phase 0xA at step 0, 2, 4 or 6 for mode 0 to 3 (another mode gives step 0). */
void func_002813F0(unsigned char *p, int mode);
/* Mode 0, phase 0xE, step 0, step argument a1. */
void Obj2810_SetState_E_a1(char *a0, int a1);
/* Mode 0, phase 0xB, step 0, step argument 0. */
void Obj2810_ClearState_B(char *a0);
/* Mode 0, phase 0xC, step 0, step argument 0. */
void Obj2810_ClearState_C(char *a0);
/* Mode 0, phase 0xD, step 0, step argument a1. */
void Obj2810_SetState_D_a1(char *a0, int a1);
/* Clear mode, phase, step and the step argument (0x2F4..0x2F7). */
void ClearBytes2F4To2F7_283170(char *a0);
/* Mode 0, phase 2, step 0, step argument a1. */
void SetBytes2F4Mode2_2831B0(char *a0, char a1);
/* Mode 0, phase 4, step 0, step argument 0. */
void SetBytes2F4Mode4_283240(char *a0);
/* Mode 0, phase 5, step 0, step argument 0. */
void SetBytes2F4Mode5_283258(char *a0);
/* Mode 0, phase 7, step 0, step argument a1. */
void SetBytes2F4Mode7_283270(char *a0, char a1);
/* Mode 0, phase 8, step 0, step argument a1. */
void SetBytes2F4Mode8_283288(char *a0, char a1);
/* Phase 0xC at step 2 when a1 is 1, else step 0. */
void func_00283378(int a0, unsigned char a1);
/* Put a newly entered enemy at data's position (also its home position posA)
 * and heading, keep parent at 0x628, set unk531 to 3, clear its state fields,
 * set the floats at 0x630, 0x644 and 0x3A8 to 1.0, restart its HUD bar
 * animation (the record picked by actor id 0x2A0 to 0x2FF), set texFlags bit
 * 0x08000000 and give it the default effect handle (effNo -1, effArg 2).
 * Returns 1. */
int func_0028EBF0(struct cGameObj *self, struct SET_EM_DATA *data, void *parent);
/* Kill the effects of self's sequence data and the one in effNo; effNo goes
 * back to -1 and effArg to 2. */
void func_002A8718(struct cGameObj *self);
/* 1 when target is within range of the object on the ground plane, else 0. capVu0MagnitudeSqXZ
 * gives the squared distance, and range is compared with that as it is (0017e058.c). */
int cGameObj_isWithinRangeXZ(struct cGameObj *self, cVec *target, float range);

/* One step of the tint alpha: down when dist, a squared distance, is over 900 (30 units), else up.
 * Down starts from at most 1.0 and is see-through; at 0.15 or below, alpha 0 and CMODEL_F_SHOWN
 * instead (0x2858E8..0x2859E0). Up is see-through until it reaches 1.0 (0x2859A0..0x2859EC).
 * func_002856C0 and func_00289E38 have the same code; that it was a helper is our guess. */
static __inline__ void cGameObj_fadeStep(struct cGameObj *self, float dist)
{
    if (dist > 900.0f) {
        if (self->tint.w > 1.0f)
            self->tint.w = 1.0f;
        self->tint.w -= 0.1f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        if (self->tint.w <= 0.15f) {
            self->objFlags |= CMODEL_F_SHOWN;
            self->tint.w = 0.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
    } else {
        self->tint.w += 0.1f;
        if (self->tint.w >= 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        } else {
            self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        }
    }
}

/* Set the hit points to hp, at most hpMax. That it was a helper is our guess; written in place in
 * func_001846D8, 34 words differ (of 210). */
static __inline__ void cGameObj_setHpClamped(struct cGameObj *self, int hp)
{
    if (hp >= self->hpMax)
        self->hp = self->hpMax;
    else
        self->hp = hp;
}

/* o's world position, the translation row of its matrix, into out; returns out. A helper is our
 * guess: retail builds the vector while evaluating the second operand of a subtraction
 * (0x28F184..0x28F1A8). */
static __inline__ cVec *cGameObj_getWorldPos(cVec *out, const struct cGameObj *o)
{
    cVec_set4(out, o->mtx[12], o->mtx[13], o->mtx[14], 1.0f);
    return out;
}

#endif /* GODHAND_CGAMEOBJ_H */
