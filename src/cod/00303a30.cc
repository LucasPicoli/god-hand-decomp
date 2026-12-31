/* sn-2.95.3-136 matched TU. C++: cOmBase_childAtRangeFrame takes its bounds as const int &; with
 * cOmBase_childAtIdx called directly instead, as C, 15 words differ (of 482). */
extern "C" {
#include "godhand/espSys.h"
#include "godhand/cNode.h"
#include "godhand/espSpawn.h"
#include "godhand/cOmBase.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* d = (x, y, z); w is left alone. Built in a temporary, as retail does before each copy. */
static __inline__ void cVec_setXYZ(cVec *d, float x, float y, float z)
{
    cVec t;

    cVec_set4(&t, x, y, z, 1.0f);
    cVec_copy3(d, &t);
}

/* Member-by-member copy of the start parameters (0x303E90..0x303F6C). A helper is our guess. */
static __inline__ void cEffectParam_copy(cEffectParam *d, const cEffectParam *s)
{
    cVec_copy3(&d->color, &s->color);
    cVec_copy3(&d->unk10, &s->unk10);
    cVec_copy3(&d->unk20, &s->unk20);
    d->scale = s->scale;
    d->size = s->size;
    d->unk44 = s->unk44;
    d->flags = s->flags;
    d->unk4C = s->unk4C;
    d->unk4D = s->unk4D;
    d->unk4E = s->unk4E;
    d->unk4F = s->unk4F;
    d->unk50 = s->unk50;
    cVec_copy3(&d->unk60, &s->unk60);
    d->unk70 = s->unk70;
    d->unk72 = s->unk72;
    d->unk74 = s->unk74;
    d->unk75 = s->unk75;
    d->unk76 = s->unk76;
    d->unk78 = s->unk78;
}

/* Part no of obj, or 0 when no is out of range. The helper is our guess: with the call written out,
 * 481 for 482 instructions. */
static __inline__ cParts *espObj_childAt(cObj *obj, int *frame, int no)
{
    /* cObj has partNum and children at cOmBase's offsets (0x2B4, 0x278). */
    return cOmBase_childAtRangeFrame((cOmBase *)obj, frame, no, 0);
}

/* Sets up emitter self from spawn record rec for the object obj. follow, handle, kind and id are
 * stored as given; a non-null param replaces flags2 (without EFFECT_PARAM_EVENT_OWNER) and, later,
 * self->param. The seed is rec->unk28E, or irand() when that is 0. The record's emit block gives
 * the velocity, rotation, offsets and translation; bit 0x80 of flags2 negates x of the velocity
 * and offsets, and y and z of rot and unk1C instead of their x.
 * The part comes from rec->lock, or from param->unk4C when that is >= -3 and not -1. For a part
 * number >= -2 other than -1 with an object: a number past the part count writes the effect
 * type's name to an unused buffer and returns 0; -2 rides on the object itself; a mirrored part
 * moves to its link and writes that index to self->param.unk4C, or writes the name again when it
 * has none. -3 returns 0.
 * Then func_00302988 runs. With no parent the transform from self and the parameter offsets sets
 * the rotation and translation. Records with flag 0x40000 or 0x8000 and an owner copy the owner's
 * mode and phase. Returns 1. */
__attribute__((section(".text.func_00303A30")))
int func_00303A30(espEmitter *self, espSpawn *rec, cObj *obj, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id)
{
    espSpawnEmit emit;
    cVec v;
    unsigned long mirror; /* 64 bits wide: as an int, 483 for 482 instructions */
    int no;

    /* unk10C is still an int on the header. */
    self->unk10C = (int)follow;
    self->unk110 = handle;
    self->unk18E = id;
    self->unk18C = kind;
    /* The owner field is typed as cGameObj; callers pass a cObj. */
    self->owner = (cGameObj *)obj;
    if (param != 0)
        self->flags2 = param->flags & ~EFFECT_PARAM_EVENT_OWNER;
    if (rec->unk28E != 0)
        self->seed = rec->unk28E;
    else
        self->seed = irand();
    /* cEffectParam's callers call this bit LOOP; here it mirrors x. */
    mirror = (self->flags2 & EFFECT_PARAM_LOOP) != 0;
    emit = rec->emit;
    cVec_set4(&v, emit.dir[0], emit.dir[1], emit.dir[2], 1.0f);
    sceVu0Normalize(&v, &v);
    sceVu0ScaleVectorXYZ(&v, &v, emit.speed);
    if (mirror)
        v.x = -v.x;
    self->vel[0] = v.x;
    self->vel[1] = v.y;
    self->vel[2] = v.z;
    self->unk174 = emit.unkA8;
    self->unk178 = -emit.unkAC;
    self->unk18A = emit.unk04 * 2;
    if (!mirror) {
        cVec_setXYZ(&v, emit.rot[0], emit.rot[1], emit.rot[2]);
        func_002B6230((char *)self, &v.x); /* it takes the node as bytes */
        cVec_setXYZ(&v, emit.unk1C[0], emit.unk1C[1], emit.unk1C[2]);
        self->unk128[0] = v.x;
        self->unk128[1] = v.y;
        self->unk128[2] = v.z;
    } else {
        cVec_setXYZ(&v, emit.rot[0], -emit.rot[1], -emit.rot[2]);
        func_002B6230((char *)self, &v.x); /* it takes the node as bytes */
        cVec_setXYZ(&v, emit.unk1C[0], -emit.unk1C[1], -emit.unk1C[2]);
        self->unk128[0] = v.x;
        self->unk128[1] = v.y;
        self->unk128[2] = v.z;
    }
    cVec_setXYZ(&v, emit.unk3C[0], emit.unk3C[1], emit.unk3C[2]);
    if (mirror)
        v.x = -v.x;
    self->unk14C[0] = v.x;
    self->unk14C[1] = v.y;
    self->unk14C[2] = v.z;
    cVec_setXYZ(&v, emit.unk4C[0], emit.unk4C[1], emit.unk4C[2]);
    if (mirror)
        v.x = -v.x;
    self->unk158[0] = v.x;
    self->unk158[1] = v.y;
    self->unk158[2] = v.z;
    cVec_setXYZ(&v, emit.trans[0], emit.trans[1], emit.trans[2]);
    if (mirror)
        v.x = -v.x;
    cNode_setLocalTranslation(&self->base, &v);
    cVec_setXYZ(&v, emit.unk7C[0], emit.unk7C[1], emit.unk7C[2]);
    if (mirror)
        v.x = -v.x;
    self->unk164[0] = v.x;
    self->unk164[1] = v.y;
    self->unk164[2] = v.z;

    no = rec->lock;
    if (param != 0) {
        cEffectParam_copy(&self->param, param);
        if (param->unk4C >= -3 && param->unk4C != -1)
            no = param->unk4C;
    }
    if (no >= -2 && no != -1) {
        if (obj != 0) {
            cParts *part;

            /* (cOmBase *) here and below: obj has partNum and children at the same offsets */
            if (no >= getPartNum((cOmBase *)obj)) {
                char name[0x30];

                getEffTypeString(name, self->unk18C);
                return 0;
            }
            {
                int frame[3]; /* the count's dead store, at sp+0x100 */

                /* (cParts *): the object starts with the same node */
                part = no == -2 ? (cParts *)obj : espObj_childAt(obj, frame, no);
            }
            if (no != -2 && mirror && part != 0) {
                if (part->link != 0) {
                    int frame[3];

                    part = part->link;
                    /* (cOmBase *) as above */
                    self->param.unk4C = part - cOmBase_childAt((cOmBase *)obj, frame, 0);
                } else {
                    char name[0x30];

                    getEffTypeString(name, self->unk18C);
                }
            }
            self->parent = part;
        }
    } else if (no == -3) {
        return 0;
    }
    func_00302988(self, rec);
    if (self->parent == 0) {
        float m[4][4];
        cVec rot;
        float rm[4][4];
        float tm[4][4];
        cVec trans;

        MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
        MtxInitRotVec(rm[0], &self->param.unk10, 0);
        MtxInitTransVec(tm[0], &self->param.unk20.x);
        MtxMultiply(rm[0], tm[0], rm[0]);
        MtxMultiply(m[0], m[0], rm[0]);
        cVec_zero(&rot);
        func_00147C88(&rot, m, 0);
        func_002B6230((char *)self, &rot.x); /* as bytes */
        cVec_zero(&trans);
        ForwardVec3At30_147C60(&trans, m[0]);
        cNode_setLocalTranslation(&self->base, &trans);
    }
    if (espEmitter_recFlag(self, 0x40000) || espEmitter_recFlag(self, 0x8000)) {
        if (self->owner != 0) {
            self->unk226 = self->owner->mode;
            self->unk227 = self->owner->phase;
        }
    }
    return 1;
}

}
