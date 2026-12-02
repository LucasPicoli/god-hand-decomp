/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 63 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vecInline.h"

extern void func_00147C88(void *a0, void *a1, int a2);

#define VT_LOCKON_POS 16

typedef struct cOmShatter {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x608 - 0x5E0];
    cOmBreakDebris *piece;             /* 0x608 */
    signed char shattered;              /* 0x60C */
    char unk60D;
    short timer;                        /* 0x60E */
    char unk610[0x620 - 0x610];
} cOmShatter;                           /* 0x620 */

static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    /* The const int & helper; a by-value copy of it: 45 words off. */
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void piece_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin, float gravity)
{
    cVec one;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    vec4_set_point(&one.x, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &one.x);
    rec->gravity = gravity;
}

/* Detach child part no and launch its shatter debris record with jittered velocity and spin;
 * returns early when no is out of range or the child pointer is null. Actor 800 uses tighter
 * horizontal jitter, and actors 0x403..0x405 damp launch speed by height above the lock-on point. */
__attribute__((section(".text.func_001C3090")))
void func_001C3090(cOmShatter *self, unsigned int no, cVec *vel, cVec *spin)
{
    /* childAtRange's dead count store at sp+0 (sw at 0x1C30C8 and six more);
     * frame[1]: 164 words off. */
    int frame[3];
    cVec p __attribute__((aligned(16)));
    cVec v __attribute__((aligned(16)));

    if (no >= self->base.partNum)
        return;
    if (childAtRange(&self->base, frame, no, 0) == 0)
        return;
    childAtRange(&self->base, frame, no, 0)->partFlags |= CPARTS_NO_LOCAL;
    childAtRange(&self->base, frame, no, 0)->partFlags |= CPARTS_NO_PARENT;
    CVEC_COPY(p, vel);
    CVEC_COPY(v, spin);
    switch (self->base.actorId) {
    case 800:
        p.x += fRand1_1() * 0.05f;
        p.y += 0.0f;                    /* retail adds the 0.0 too; without it: 14 words off */
        p.z += fRand1_1() * 0.05f;
        break;
    case 0x403:
    case 0x404:
    case 0x405:
        if (childAtRange(&self->base, frame, no, 0) != 0) {
            /* Block scope lets these share the frame as retail does; at
             * function scope: 19 words off. */
            cVec lock __attribute__((aligned(16)));
            cVec at;
            cOmBase *part;
            float d;
            float s;

            CVEC_COPY(lock, CVCALL_FN(&self->base, VT_LOCKON_POS, cVec *(*)(void *))(
                                CVCALL_THIS(&self->base, VT_LOCKON_POS)));
            part = childAtRange(&self->base, frame, no, 0);
            vec4_set_point(&at.x, part->mtx[12], part->mtx[13], part->mtx[14]);
            d = at.y - lock.y - 2.0f;
            if (d < 0.0f)
                s = 1.0f;
            /* d >= 0.0f is redundant but retail tests it: 15 words off without */
            else if (d >= 0.0f && d < 2.0f)
                s = (2.0f - d) * 0.5f;
            else
                s = 0.0f;
            p.x += fRand1_1() * 0.2f;
            p.y += fRand0_1() * 0.4f;
            p.z += fRand1_1() * 0.2f;
            CVEC_MUL_SCALAR(p, s);
        }
        break;
    default:
        p.x += fRand1_1() * 0.2f;
        p.y += fRand0_1() * 0.4f;
        p.z += fRand1_1() * 0.2f;
        break;
    }
    v.x += fRand1_1() * 0.1f;
    v.y += fRand1_1() * 0.1f;
    v.z += fRand1_1() * 0.1f;
    if (childAtRange(&self->base, frame, no, 0) == 0)
        return;
    piece_launch(&self->piece[no], childAtRange(&self->base, frame, no, 0)->mtx, &p, &v, -0.02f);
}

}
