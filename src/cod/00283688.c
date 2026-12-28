/* sn-2.95.3-136 matched TU. */

#include "godhand/cEmLinked.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cObjBase.h"
#include "godhand/cloth.h"

extern unsigned int D_00747A78;
extern void cModel_calcParts(void *model);
extern void func_00283AA8(cEmLinked *self);
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);
/* Declared void here, so this file can't include cNode.h: with the header's cVec * return,
 * cEffEmitter_spawnEffect has 7 words that differ (of 205). */
extern void CopyVec16From20_B62E0(void *dst, void *self);
extern void UpdateObjByIndexedOp_2FBE50(void *self);
extern void func_002FBED0(void *self);
extern void *cCamera_getScreenPos(void *dst, void *camera, void *world);
extern void *D_005CAFF0;
extern int CallThenReturnPlusB0_002B6420_2B61B0(int a0);
extern void MtxCopy(void *dst, void *src);
extern void func_00147C88(void *a0, void *a1, int a2);

/* sn-2.95.3-136 */












#define EMLINK_SYS_LOCK     0x40000000  /* D_00747A78: events hold the game */
#define EMLINK_STATE_HELD   4           /* state byte: run the method at table entry 11 */
#define EMLINK_F_ATTACHED   0x2         /* flag word bit: the parts follow the link */
#define EMLINK_STATE(s)     (*(unsigned char *)((char *)(s) + 0x2F4))
#define EMLINK_FLAGS(s)     (*(int *)((char *)(s) + 0x2F0))
#define EMLINK_PART_IDX(s)                                                                         \
    (*(int *)((char *)(s) + 0x21B4)) /* which child of the link it rides on */
#define EMLINK_VCALL_HELD   11

typedef void (*EmLinkFn)(void *);

static __inline__ unsigned char childOk(cOmBase *b, int *frame, int idx)
{
    int n;
    return (*frame = n = b->partNum, idx >= 0 && idx < n);
}

/* Child idx of b, or 0 when idx is out of range; the count goes to *frame. */
static __inline__ cParts *partAt(cOmBase *b, int *frame, int idx)
{
    return childOk(b, frame, idx) ? (cParts *)b->children[idx] : 0;
}

/* Per-frame follow step of an enemy that rides a linked object. While no event
 * holds the game it runs the held-state method, then either carries its parts
 * by the offset between its first part and the link's part, or copies the
 * link's position, rotation, alpha and draw flags; then it rebuilds the parts
 * and runs the push step. */
__attribute__((section(".text.cEmLinked_followLink")))
void cEmLinked_followLink(cEmLinked *self)
{
    struct {
        float d[4];
        int n[4];
        cVec r;
        cVec t;
    } fr;
    cParts *a;
    cParts *b;
    cParts *p;
    int i;

    if (D_00747A78 & EMLINK_SYS_LOCK) return;
    switch (EMLINK_STATE(self)) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case EMLINK_STATE_HELD:
        CVCALL_FN((cParts *)self, EMLINK_VCALL_HELD,
                  EmLinkFn)(CVCALL_THIS((cParts *)self, EMLINK_VCALL_HELD));
        break;
    }
    if (EMLINK_FLAGS(self) & EMLINK_F_ATTACHED) {
        if (self->link != 0) {
            VU0_SQC2_VF0(fr.d, 0);
            a = partAt((cOmBase *)self, &fr.n[0], 0);
            b = partAt((cOmBase *)self->link, &fr.n[0], EMLINK_PART_IDX(self));
            if (a != 0) {
                if (b != 0) {
                    {
                        cVec *to = b->pos;
                        cVec *from = a->pos;
                        cVec *r = &fr.r;

                        /* d = to - from through the vector class's return slot */
                        VU0_SQC2_VF0_MEM(&fr.t, 0);
                        VU0_VSUB_XYZ_MEM(&fr.t, 0, to, from);
                        VU0_LQC2(4, &fr.t, 0);
                        VU0_SQC2_MEM(4, &fr.r, 0);
                        if ((cVec *)fr.d != r) {
                            fr.d[0] = fr.r.x;
                            fr.d[1] = fr.r.y;
                            fr.d[2] = fr.r.z;
                        }
                    }
                    p = ((cParts *)self)->next;
                    for (i = 0; i < ((cOmBase *)self)->partNum; i++) {
                        p->mtx[12] += fr.d[0];
                        p->mtx[13] += fr.d[1];
                        p->mtx[14] += fr.d[2];
                        p = p->next;
                    }
                    /* casts: the actor starts with cObj's fields, and its PEN_INFO records are
                     * at 0x5B0, which cEm00.h has as a flag word */
                    func_00107C68((struct cObj *)self, &self->cloth,
                                  (PEN_INFO *)((char *)self + 0x5B0));
                }
            }
        }
    }
    if (self->link != 0) {
        b = partAt((cOmBase *)self->link, (int *)&fr.d[0], EMLINK_PART_IDX(self));
        cVec_copy3(((cParts *)self)->pos, ((cParts *)self->link)->pos);
        if (b != 0) {
            a = partAt((cOmBase *)self, (int *)&fr.d[0], 0);
            cVec_copy3(a->pos, b->pos);
        }
        cVec_copy3(&((cParts *)self)->rot, &b->rot);
        ((cModel *)self)->tint.w = ((cModel *)self->link)->tint.w;
        ((cModel *)self)->objFlags &= 0xFFFFFFEF;
        ((cModel *)self)->objFlags |= ((cModel *)self->link)->objFlags & 0x10;
        if (((cModel *)self->link)->objFlags & CMODEL_F_HIDDEN) {
            ((cModel *)self)->objFlags |= CMODEL_F_HIDDEN;
        } else {
            ((cModel *)self)->objFlags &= ~CMODEL_F_HIDDEN;
        }
    }
    cModel_calcParts(self);
    func_00283AA8(self);
}

/* sn-2.95.3-136 */



typedef struct Blob16 {
    char b[16];
} Blob16;

/* The object that starts an effect every period-th tick (field names are ours). */
typedef struct cEffEmitter {
    char unk000[0x104];
    int effFlags;               /* 0x104 copied to the effect's flags */
    char unk108[8];
    char *owner;                /* 0x110 */
    char unk114[0x74];
    Blob16 scale;               /* 0x188 unaligned */
    char unk198[0x8C];
    unsigned short tick;        /* 0x224 */
    char unk226[0x14];
    short kind;                 /* 0x23A */
    unsigned short id;          /* 0x23C */
    char unk23E[0x72];
    int effKind;                /* 0x2B0 -1: use kind and id */
    int effId;                  /* 0x2B4 */
    int onScreen;               /* 0x2B8 1: place the effect at the screen position */
    unsigned short arg;         /* 0x2BC */
    unsigned char period;       /* 0x2BE 0: every tick, and run the indexed op */
    unsigned char toFloor;      /* 0x2BF 1: drop the point to the floor below */
    unsigned char fixedSize;    /* 0x2C0 */
    char unk2C1[3];
    float sizeScale;            /* 0x2C4 */
} cEffEmitter;

typedef struct Frame {
    cEffectParam e;     /* 0x30 */
    cVec a;             /* 0xB0 */
    cVec b;             /* 0xC0 */
    cVec d;             /* 0xD0 */
    float m[16];        /* 0xE0 */
} Frame;

/* Declared void here: the void* the definition returns would hold $v0 across the 0x2C0 test
 * (198/205). */

extern int ChkLine(void *a0, void *a1, void *a2, int a3, int a4, int a5, int a6,
                   int a7, int a8, int a9, int a10, int a11, int a12);

/* Every period-th tick, start the emitter's effect at its position, its screen
 * position or the floor below it, then run the object's per-tick update. */
__attribute__((section(".text.cEffEmitter_spawnEffect")))
void cEffEmitter_spawnEffect(cEffEmitter *self)
{
    Frame f;
    cEffectParam *e;
    cVec *pos;

    if (self->period == 0
        || self->tick % self->period == 0) {
        e = &f.e;
        e->color.x = 1.0f;
        e->color.y = 1.0f;
        e->color.z = 1.0f;
        e->color.w = 1.0f;
        VU0_SQC2_VF0_MEM(&f.e.unk10, 0);
        pos = &f.e.unk20;
        VU0_SQC2_VF0_MEM(&f.e.unk20, 0);
        {
            float *q = &e->scale.x;

            q[0] = 1.0f;
            q[1] = 1.0f;
            q[2] = 1.0f;
            q[3] = 1.0f;
        }
        e->unk4C = -1;
        e->unk4F = 0xFF;
        e->size = 1.0f;
        e->unk44 = 0;
        e->flags = 0;
        e->unk4D = 0;
        e->unk4E = 0;
        e->unk50 = 0;
        VU0_SQC2_VF0_MEM(&f.e.unk60, 0);
        e->unk70 = 0;
        e->unk72 = 0;
        e->unk74 = 0;
        e->unk78 = 0;
        if (self->onScreen == 1) {
            *(Blob16 *)&f.e.scale = self->scale;
            StoreVecFromFieldB0_2B6160(&f.a, self);
            cCamera_getScreenPos(&f.b, D_005CAFF0, &f.a);
            f.e.unk20.x = f.b.x;
            f.e.unk20.y = f.b.y;
            f.e.unk20.z = 0.0f;
        } else {
            StoreVecFromFieldB0_2B6160(&f.a, self);
            f.e.unk20.x = f.a.x;
            f.e.unk20.y = f.a.y;
            f.e.unk20.z = f.a.z;
            *(Blob16 *)&f.e.scale = self->scale;
            if (self->toFloor == 1) {
                cVec *from;
                cVec *to;
                cVec *hit;

                /* the line from 1 above the point to 11 below it */
                VU0_LQC2_SQC2_MEM(4, &f.a, pos);
                to = &f.b;
                VU0_LQC2_SQC2_MEM(4, &f.b, pos);
                VU0_SQC2_VF0_MEM(&f.d, 0);
                from = &f.a;
                hit = &f.d;
                f.a.y += 1.0f;
                f.b.y -= 11.0f;
                ChkLine(from, to, hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1);
                f.e.unk20.x = f.d.x;
                f.e.unk20.y = f.d.y;
                f.e.unk20.z = f.d.z;
            }
            MtxCopy(f.m, (void *)CallThenReturnPlusB0_002B6420_2B61B0((int)self));
            VU0_SQC2_VF0_MEM(&f.a, 0);
            func_00147C88(&f.a, f.m, 0);
            if (*(signed char *)(self->owner + 0x197) == 0) {
                f.e.unk10.x = f.a.x;
                f.e.unk10.y = f.a.y;
                f.e.unk10.z = f.a.z;
            }
        }
        f.e.flags = self->effFlags;
        f.e.unk70 = self->arg;
        CopyVec16From20_B62E0(&f.a, self);
        if (self->fixedSize == 0) {
            f.e.size = self->sizeScale * f.a.x;
        }
        if (self->effKind == -1) {
            if (self->effId != 0) {
                f.e.unk74 = self->effId;
                SetEffect(self->kind, self->id, 0, &f.e, -1,
                          EFFECT_FOLLOW_OWNER);
            }
        } else {
            SetEffect(self->effKind, self->effId + 1, 0, &f.e, -1,
                      EFFECT_FOLLOW_OWNER);
        }
    }
    if (self->period == 0) {
        UpdateObjByIndexedOp_2FBE50(self);
    }
    func_002FBED0(self);
}
