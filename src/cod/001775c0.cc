/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 47 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

extern void MtxMultiply(void *dst, void *a, void *b);

/* const: a .rodata table; SN keeps its byte pairs out of reload paths (non-const: 57 words off). */
extern const cOmPartGroup D_004213A0[];

extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void func_00178068(void *a0, int a1);
extern void func_001780D8(char *p, unsigned int layer, int idx);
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
 * int frame[1] at each site: 114 words off. */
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

/* Breakable object phase machine (phases 0..5): break the hit part and return to mode 0 if no
 * parts are marked broken; otherwise launch remaining parts and the core as debris, play the
 * break effect and sound, hold for 20 frames (phase 1), break each part still whole, sync layer-5 child matrices and break
 * the core (phase 2), wait 25 frames then disable body hit (phase 3), fade tint.w over 15
 * frames (phase 4), and enter mode 3 (phase 5). */
__attribute__((section(".text.func_001775C0")))
void func_001775C0(cOmBreakPart *self)
{
    switch (self->base.phase) {
    case 0: {
        cVec ofs __attribute__((aligned(16)));
        cVec spin __attribute__((aligned(16)));
        unsigned int i;
        unsigned int k;                 /* its own counter: reusing i, 30 words differ */
        int n;

        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        switch (self->lastPart) {
        case 0:
            func_001780D8((char *)self, 0, 3);
            break;
        case 1:
            func_001780D8((char *)self, 1, 4);
            break;
        }
        func_00178068(self, self->lastPart);
        n = 0;
        for (k = 0; k < 2; k++) {
            if (bit_test(self->broken, k)) {
                n++;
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
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        ofs.w = 1.0f;
        VU0_SQC2_VF0_MEM(&spin, 0);
        spin.x += fRand1_1() * 0.01f;
        spin.y += fRand1_1() * 0.01f;
        spin.z += fRand1_1() * 0.01f;
        for (i = 0; i < 2; i++) {
            /* Block-scoped frame shares stack slot 0($sp) with the core block and case 2. */
            int frame[3];
            if (!bit_test(self->broken, i)) {
                ((cParts *)childAtRange(&self->base, frame, D_004213A0[i].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, frame, D_004213A0[i].first, 0))->partFlags |= CPARTS_NO_PARENT;
                {
                    int idx = D_004213A0[i].first;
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
                ((cParts *)childAtRange(&self->base, frame, D_004213A0[2].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, frame, D_004213A0[2].first, 0))->partFlags |= CPARTS_NO_PARENT;
                idx = D_004213A0[2].first;
                p = childAtRange(&self->base, frame, idx, 0);
            }
            debris_launch(&self->debris[idx], p->mtx, &ofs, &spin, -0.02f);
        }
        if (self->fxId != 0) {
            SetEffect(self->fxKind, self->fxId, 0, 0, -1, (cObj *)-1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 20;
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollActive(self->bodyHit, 1);
        }
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2: {
        int frame[3];
        float *rootMtx;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (!bit_test(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001780D8((char *)self, 0, 3);
                    break;
                case 1:
                    func_001780D8((char *)self, 1, 4);
                    break;
                }
            }
        }
        rootMtx = childAtRange(&self->base, frame, D_004213A0[2].first, 0)->mtx;
        for (i = D_004213A0[5].first; i < (unsigned int)(D_004213A0[5].first + D_004213A0[5].num); i++) {
            MtxMultiply(childAtRange(&self->base, frame, i, 0)->mtx, rootMtx,
                        ((cParts *)childAtRange(&self->base, frame, i, 0))->mtxLocal);
        }
        func_001780D8((char *)self, 2, 5);
        self->timer = 25;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    case 3:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 4;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->bodyHit != 0) {
                cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
            }
        }
        break;
    case 4:
        self->base.tint.w = (float)--self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 5;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 5:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
}

}
