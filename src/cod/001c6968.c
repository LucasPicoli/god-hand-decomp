/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmThrow.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cObjSimple.h"
#include "godhand/cOmSub.h"
#include "godhand/rand.h"
#include "godhand/cModelFn.h"

/* sn-2.95.3-136 matched TU. */

/* Attach this prop to `parent` (or to its child `idx`; -1 = the parent itself) with two offsets.
 * Does nothing when the parent or the child is missing. Turns the parent follow on. */
__attribute__((section(".text.cObjSimple_SetParentInfo")))
void cObjSimple_SetParentInfo(cObjSimple *self, cObjSimple *parent, int idx,
                              cVec *ofsA, cVec *ofsB)
{
    char hold[16];
    cVec *d;

    if (parent == 0) {
        return;
    }
    if (idx != -1) {
        cOmBase *e;
        int ok;
        int cnt;

        ok = 0;
        cnt = parent->partNum;
        *((int *) hold) = cnt;
        if (idx >= 0) {
            ok = idx < cnt;
            cnt = 0;
        }
        if (ok & 0xFF) {
            e = parent->children[idx];
        } else {
            e = 0;
        }
        if (e == 0) {
            return;
        }
    }
    self->parentObj = parent;
    self->parentIdx = idx;
    d = &self->parentOfsA;
    if (d != ofsA) {
        d->x = ofsA->x;
        d->y = ofsA->y;
        d->z = ofsA->z;
    }
    d = &self->parentOfsB;
    if (d != ofsB) {
        d->x = ofsB->x;
        d->y = ofsB->y;
        d->z = ofsB->z;
    }
    self->parentOn = 1;
}

/* sn-2.95.3-136 matched TU. */



__attribute__((section(".text.cOmSub_initMove3_y")))
void cOmSub_initMove3_y(cOmSub *self, struct cObj *owner, int idx, const cVec *dir, float highY,
                        float lowY, float extra)
{
    char *a = (char *)self;             /* casts: the body works on both as bytes */
    unsigned char *obj = (unsigned char *)owner;
    char hold[16];
    char *e;

    if (obj != 0) {
        if (idx >= 0) {
            char *e2;
            int cnt;

            cnt = *((unsigned char *) (obj + 0x2B4));
            *((int *) hold) = cnt;
            if (idx < cnt) {
                e2 = *((char **) (*((char **) (obj + 0x278)) + idx * 4));
            } else {
                e2 = 0;
            }
            e = e2;
        } else {
            e = (char *) obj;
        }
        if (e != 0) {
            float *d;
            float *s;

            *((char **) (a + 0x4)) = (char *) obj;
            *((char **) (a + 0x8)) = e;
            if (idx >= 0) {
                *((char **) (a + 0x40)) = *((char **) (e + 0xD0));
            } else {
                *((char **) (a + 0x40)) = *((char **) (e + 0xF0));
            }
            d = (float *) (a + 0x70);
            s = *((float **) (a + 0x40));
            if (d != s) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
            }
            d = (float *) (a + 0x80);
            s = (float *) (e + 0x100);
            if (d != s) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
            }
        }
    }
    SubRec_initCenter(self, dir, highY, lowY, extra);
}

/* sn-2.95.3-136 matched TU. */



/* Throw it with velocity v: phase 1, parent cleared; with a body, put it back at bodyAnchor at
 * a random 0 to 60 degree z angle and clear unk640. */
__attribute__((section(".text.cOmThrow_SetThrow")))
void cOmThrow_SetThrow(cOmThrow *self, const cVec *v)
{
    char hold[16];
    cOmBase *body;
    int cnt;
    cVec *d;
    const cVec *s;

    self->base.mode = 0;
    self->base.phase = 1;
    self->base.step = 0;
    self->base.stepArg = 0;
    d = &self->vel;
    s = v;
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
    self->parent = 0;
    cnt = self->base.partNum;
    /* retail stores the part count at $sp+0 (0x1C8C34) and never reads it; without this, 52 for
     * 53 instructions */
    *((int *) hold) = cnt;
    if (cnt != 0) {
        body = self->base.children[0];
    } else {
        body = 0;
    }
    if (body != 0) {
        cVec *dd;
        cVec *ss;

        dd = body->anchor;
        ss = &self->bodyAnchor;
        if (dd != ss) {
            dd->x = ss->x;
            dd->y = ss->y;
            dd->z = ss->z;
        }
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z = fRand1_1() * 0.5235987901687622f + 0.5235987901687622f;
        self->unk640 = 0;
    }
}

/* sn-2.95.3-136 matched TU. */



/* cOmWeapon::setThrow: throw a weapon with velocity v for thrower: let go of the holder, aim the collision body and enter state 3. */
__attribute__((section(".text.cOmWeapon_setThrow")))
void cOmWeapon_setThrow(cOmWeapon *self, const cVec *v, cGameObj *thrower)
{
    char hold[16];
    cGameObj *par;
    cOmBase *body;
    int cnt;

    par = self->parent;
    if (par != 0) {
        cVec *d;
        cVec *s;

        d = &self->base.posA;
        s = par->pos;
        if (d != s) {
            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
        }
    }
    self->base.tint.w = 1.0f;
    self->base.objFlags = self->base.objFlags & 0xFFFFFFEF;
    self->parent = 0;
    self->fallSpeed = 0.0f;
    cnt = self->base.partNum;
    *((int *) hold) = cnt;
    if (cnt != 0) {
        body = self->base.children[0];
    } else {
        body = 0;
    }
    if (body != 0) {
        cVec *d;
        const cVec *s;

        body->parent = (struct cParts *)&self->base;
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z = 0.0f;
        cModel_calcParts((cModel *)self); /* (cModel *): cOmWeapon starts with cModel's fields */
        d = &self->vel;
        s = v;
        if (d != s) {
            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
        }
        self->thrower = thrower;
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}

/* sn-2.95.3-136 matched TU. */




/* Throw a weapon at the player with velocity v: like setThrow, but the collision body gets a random spin (stored in rot.z) and the state is 5. */
__attribute__((section(".text.cOmWeapon_setThrowPL")))
void cOmWeapon_setThrowPL(cOmWeapon *self, const cVec *v)
{
    char hold[16];
    cGameObj *par;
    cOmBase *body;
    int cnt;

    par = self->parent;
    if (par != 0) {
        cVec *d;
        cVec *s;

        d = &self->base.posA;
        s = par->pos;
        if (d != s) {
            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
        }
    }
    self->base.tint.w = 1.0f;
    self->base.objFlags = self->base.objFlags & 0xFFFFFFEF;
    self->parent = 0;
    self->fallSpeed = 0.0f;
    cnt = self->base.partNum;
    *((int *) hold) = cnt;
    if (cnt != 0) {
        body = self->base.children[0];
    } else {
        body = 0;
    }
    if (body != 0) {
        cVec *d;
        const cVec *s;

        body->parent = (struct cParts *)&self->base;
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z =
            fRand1_1() * 0.5235987901687622f + 0.5235987901687622f;
        cModel_calcParts((cModel *)self); /* (cModel *): cOmWeapon starts with cModel's fields */
        d = &self->vel;
        s = v;
        if (d != s) {
            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
        }
        self->base.mode = 0;
        self->base.phase = 5;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}

static inline int GetLayerObj(char *a0, int *frame, int idx)
{
    int b;

    *frame = b = *(unsigned char *)(a0 + 0x2B4);
    if (idx >= 0 && idx < b) {
        return *(int *)(*(int *)(a0 + 0x278) + idx * 4);
    }
    return 0;
}

/* Throw variant that also zeroes the body's anchor vector: velocity vel, keeps the thrower, state 4. */
__attribute__((section(".text.func_001CFB28")))
void func_001CFB28(cOmWeapon *self, const cVec *vel, cGameObj *thrower)
{
    unsigned char frame[0x10];
    cGameObj *holder;
    cVec *d;
    cOmBase *body;

    holder = self->parent;
    if (holder != 0) {
        cVec *m = holder->pos;
        d = &self->base.posA;
        if (d != m) { d->x = m->x; d->y = m->y; d->z = m->z; }
    }
    self->base.tint.w = 1.0f;
    self->base.objFlags = self->base.objFlags & 0xFFFFFFEF;
    self->parent = 0;
    self->fallSpeed = 0.0f;
    body = cOmBase_childAt(&self->base, (int *)frame, 0);
    if (body != 0) {
        body->parent = (struct cParts *)&self->base;
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z = 0.0f;
        body->anchor->x = 0.0f;
        body->anchor->y = 0.0f;
        body->anchor->z = 0.0f;
        cModel_calcParts((cModel *)self); /* (cModel *): cOmWeapon starts with cModel's fields */
        {
            cVec *d2 = &self->vel;
            if (d2 != vel) { d2->x = vel->x; d2->y = vel->y; d2->z = vel->z; }
        }
        self->thrower = thrower;
        self->base.phase = 4;
        self->base.mode = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}

/* sn-2.95.3-136 matched TU. */



__attribute__((section(".text.func_001C6968")))
void func_001C6968(cOmSub *self, unsigned int frames, const cVec *travel, float easeIn,
                   float easeOut)
{
    SubInit_init(self, frames, travel, &self->baseRot, easeIn, easeOut, 1);
}

/* sn-2.95.3-136 matched TU. */



__attribute__((section(".text.func_001C6A60")))
void func_001C6A60(cOmSub *self, unsigned int frames, const cVec *turn, float easeIn,
                   float easeOut, unsigned int flags)
{
    SubInit_init(self, frames, &self->basePos, turn, easeIn, easeOut, flags | 2);
}
