/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 63 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

extern void MtxMultiply(void *dst, void *a, void *b);
extern int irand(void);

#define VT_LOCKON_POS 16

typedef struct cOmBreakColl {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    cDamageUnit *partHit[1];            /* 0x600 */
    cDamageUnit *bodyHit;               /* 0x604 */
    char unk608[0x8];
    cOmBreakDebris debris[20];          /* 0x610..0xD90 */
    unsigned int broken[1];             /* 0xD90 */
    short timer;                        /* 0xD94 */
    char unkD96[4];
    signed char lastPart;               /* 0xD9A */
    char unkD9B;
    float floorY;                       /* 0xD9C */
    char unkDA0[8];
    void *coll;                         /* 0xDA8 */
    char unkDAC[4];
} cOmBreakColl;                         /* 0xDB0 */

/* const: a .rodata table; SN keeps its byte pairs out of reload paths (non-const: 102 words off). */
extern const cOmPartGroup D_00420FA8[];

extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern int D_005CAE50;
extern void func_0012EC58(void *pool, void *handle);
extern void func_00173638(void *a0, int a1);
extern void func_001736A8(char *p, unsigned int layer, int idx);
extern void func_00147C88(void *a0, void *a1, int a2);

static __inline__ int bit_test(unsigned int *bits, unsigned int i)
{
    return (bits[i >> 5] & (0x80000000U >> (i & 0x1F))) != 0;
}

static __inline__ void omBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* frame takes the dead count store retail keeps at the bottom of the frame;
 * int frame[1] at each site: 99 words off. */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    /* The const int & helper; a by-value copy: 11 words off. */
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void debris_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin, float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x);
    rec->gravity = gravity;
}

/* Separate inline accessors prevent CSE from hoisting &self->debris[idx] across VU0 copies. */
static __inline__ cVec *debris_posPtr(cOmBreakDebris *rec) { return &rec->pos; }
static __inline__ cVec *debris_velPtr(cOmBreakDebris *rec) { return &rec->vel; }
static __inline__ cVec *debris_spinPtr(cOmBreakDebris *rec) { return &rec->spin; }

static __inline__ void debris_copyVec(cVec *dst, const cVec *src)
{
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static __inline__ void debris_setVel(cOmBreakDebris *rec, const cVec *v)
{
    debris_copyVec(&rec->vel, v);
}

static __inline__ void debris_setSpin(cOmBreakDebris *rec, const cVec *v)
{
    debris_copyVec(&rec->spin, v);
}

/* A helper, not pos.y < self->floorY at the call: the plain compare is 9 words off. */
static __inline__ int isBelowFloor(float y, float floorY)
{
    return (y < floorY) ? 1 : 0;
}

/* Breakable object with floor bounce and collision handle (phases 0..6): break the hit part,
 * release collision and launch remaining parts + core as debris (phase 0), wait for the core
 * to drop below floorY and bounce its velocity/spin while counting timer down (phase 1), count down timer (phase 2),
 * break each part still whole, sync layer-3 child matrices and break layer 1 (phase 3), wait 25 frames and disable body
 * hit (phase 4), fade tint.w over 15 frames (phase 5), and enter mode 3 (phase 6).
 * The one-iteration loops and the one-case switch on lastPart are the one-part form of
 * the sibling units' two-part loops. */
__attribute__((section(".text.func_00172850")))
void func_00172850(cOmBreakColl *self)
{
    switch (self->base.phase) {
    case 0: {
        int n;

        SetEffect(1, 0xB, (cObj *)self, 0, -1, (cObj *)-1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x2E, (cObj *)self, 0, 0, 0, 0);
        self->floorY = CVCALL_FN(&self->base, VT_LOCKON_POS, cVec *(*)(void *))(
                           CVCALL_THIS(&self->base, VT_LOCKON_POS))->y;
        switch (self->lastPart) {
        case 0:
            func_001736A8((char *)self, 0, 2);
            break;
        }
        func_00173638(self, self->lastPart);
        n = 0;
        {
            unsigned int i;
            for (i = 0; i < 1; i++) {
                if (bit_test(self->broken, i)) {
                    n++;
                }
            }
        }
        if (n == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->coll != 0) {
            func_0012EC58(&D_005CAE50, self->coll);
            self->coll = 0;
        }
        {
            cVec ofs __attribute__((aligned(16)));
            cVec spin __attribute__((aligned(16)));
            unsigned int i;

            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            ofs.w = 1.0f;
            VU0_SQC2_VF0_MEM(&spin, 0);
            if (irand() & 1) {
                spin.x = 0.04f;
            } else {
                spin.x = -0.04f;
            }
            spin.y = fRand1_1() * 0.01f;
            spin.z = fRand1_1() * 0.02f;
            for (i = 0; i < 1; i++) {
                /* Block-scoped frame shares stack slot 0x20($sp) with the core block. */
                int frame[3];
                if (!bit_test(self->broken, i)) {
                    ((cParts *)childAtRange(&self->base, frame, D_00420FA8[3].first + i, 0))->partFlags |= CPARTS_NO_LOCAL;
                    ((cParts *)childAtRange(&self->base, frame, D_00420FA8[3].first + i, 0))->partFlags |= CPARTS_NO_PARENT;
                    {
                        int idx = D_00420FA8[3].first + i;
                        cOmBase *p = childAtRange(&self->base, frame, idx, 0);

                        debris_launch(&self->debris[idx], p->mtx, &ofs, &spin, -0.02f);
                    }
                }
            }
            {
                int idx;
                cOmBase *p;
                {
                    int frame[3];
                    ((cParts *)childAtRange(&self->base, frame, D_00420FA8[1].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                    ((cParts *)childAtRange(&self->base, frame, D_00420FA8[1].first, 0))->partFlags |= CPARTS_NO_PARENT;
                    idx = D_00420FA8[1].first;
                    p = childAtRange(&self->base, frame, idx, 0);
                }
                debris_launch(&self->debris[idx], p->mtx, &ofs, &spin, -0.016f);
            }
        }
        if (self->fxId != 0) {
            cVec fxPos __attribute__((aligned(16)));
            VU0_SQC2_VF0_MEM(&fxPos, 0);
            SetEffectPos(self->fxKind, self->fxId, 0, &fxPos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 33;
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollActive(self->bodyHit, 1);
        }
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
        /* fallthrough */
    case 1: {
        cVec pos __attribute__((aligned(16)));

        self->timer--;
        VU0_LQC2_SQC2_MEM(4, &pos, debris_posPtr(&self->debris[D_00420FA8[1].first]));
        if (isBelowFloor(pos.y, self->floorY) & 0xFF) {
            cVec vel __attribute__((aligned(16)));
            cVec spin __attribute__((aligned(16)));

            VU0_LQC2_SQC2_MEM(4, &vel, debris_velPtr(&self->debris[D_00420FA8[1].first]));
            VU0_LQC2_SQC2_MEM(4, &spin, debris_spinPtr(&self->debris[D_00420FA8[1].first]));
            vel.y *= -0.5f;
            if (spin.x > 0.0f) {
                spin.x = 0.06f;
            } else {
                spin.x = -0.06f;
            }
            debris_setVel(&self->debris[D_00420FA8[1].first], &vel);
            debris_setSpin(&self->debris[D_00420FA8[1].first], &spin);
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
    case 2:
        if (--self->timer <= 0) {
            self->base.phase = 3;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3: {
        int frame[3];
        float *rootMtx;
        unsigned int i;

        for (i = 0; i < 1; i++) {
            if (!bit_test(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001736A8((char *)self, 0, 2);
                    break;
                }
            }
        }
        rootMtx = childAtRange(&self->base, frame, D_00420FA8[1].first, 0)->mtx;
        for (i = D_00420FA8[3].first; i < (unsigned int)(D_00420FA8[3].first + D_00420FA8[3].num); i++) {
            MtxMultiply(childAtRange(&self->base, frame, i, 0)->mtx, rootMtx,
                        ((cParts *)childAtRange(&self->base, frame, i, 0))->mtxLocal);
        }
        func_001736A8((char *)self, 1, 3);
        self->timer = 25;
        self->base.phase = 4;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    case 4:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 5;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->bodyHit != 0) {
                cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
            }
        }
        break;
    case 5:
        self->base.tint.w = (float)--self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 6;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 6:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
}

}
