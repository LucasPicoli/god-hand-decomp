/* sn-2.95.3-136 matched TU. */
/* C++ for the vectors declared after the early exits and cVecOps.h's constructors (our guess). In
 * plain C, 582 words differ (of 795). */
extern "C" {
#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/bitWord.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"
}
#include "godhand/cVecOps.h"

/* The helpers below are our guess. */

/* *out = the unit vector from `from` to `to`. Retail copies the unit vector twice more before it
 * reaches *out (0x131494 to 0x1314B0). */
static __inline__ void dirTo(cVec *out, const cVec &to, const cVec &from)
{
    cVec dir;
    cVecOp diff = to - from;
    cVec unit;

    cVec_unitOf(&unit, &diff);
    CVEC_COPY(dir, &unit);
    cVec_copy3(out, &dir);
}

/* cVec_copy3 without its test for d == s: with cVec_copy3, 799 instructions for 795. */
static __inline__ void setXYZ(cVec *d, const cVec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Entry k of a body's ids. Retail keeps the array's address over the box's faces (0x131834);
 * with body->ids[k] written in place, 789 instructions for 795. */
static __inline__ struct cGameObj *&idAt(struct cGameObj **ids, unsigned int k)
{
    return ids[k];
}

/* Add id to the objects that touched body, once and up to 8 of them. */
static __inline__ void addId(cCollisionScrollSolid *body, struct cGameObj *id)
{
    if (body->idNum < 8) {
        int add = 1;

        for (unsigned int k = 0; k < body->idNum; k++) {
            if (idAt(body->ids, k) == id) {
                add = 0;
                break;
            }
        }
        if (add) {
            idAt(body->ids, body->idNum) = id;
            body->idNum++;
        }
    }
}

/* Note the hit: the face in the caller's list while it has room, id in the body, and the flag. */
static __inline__ void recordHit(cCollisionScroll *self, cCollisionScrollSolid *body,
                                 struct cGameObj *id, cCollFace *face)
{
    if (self->hitFaces != 0 && self->hitCount < self->room) {
        /* hitFaces is a void * in the header. */
        ((cCollFace **)self->hitFaces)[self->hitCount] = face;
        self->hitCount++;
    }
    addId(body, id);
    self->hit = 1;
}

extern "C" {
/* Test the ball (hitPos, radius) against every active body's faces: a board's one and a box's
 * six. A face counts when its kind is in mask, its attr has no exclude bit and the ball's centre
 * is on its front side for at least one corner. A face the ball touches pushes hitPos out to
 * radius from the touching point, measured in x and z, and is recorded with id. The two cases
 * are written out: retail gives their vectors different stack slots (dir at 0x60 and at 0x30:
 * 0x1313F4, 0x131BD8), and an inline function for both gives 789 instructions for 795. */
__attribute__((section(".text.func_001311A0")))
void func_001311A0(cCollisionScroll *self, struct cGameObj *id)
{
    cVecOp hit;

    for (cCollisionScrollSolid *body = self->firstBody; body != 0; body = body->next) {
        /* Retail reads the word with lwu (0x13120C); with !(body->flags & 1), 797
         * instructions for 795. */
        if (!TestBitOf(body->flags, 0)) {
            continue;
        }
        {
            float r = self->radius;
            cVecOp corner(self->hitPos.x - r, self->hitPos.y - r, self->hitPos.z - r);

            cVec_copy3(&self->boxMin, &corner);
        }
        {
            float r = self->radius;
            cVecOp corner(self->hitPos.x + r, self->hitPos.y + r, self->hitPos.z + r);

            cVec_copy3(&self->boxMax, &corner);
        }
        if (func_00133408(self, &self->boxMin.x, &self->boxMax.x, &body->min.x,
                          &body->max.x) == 0) {
            continue;
        }
        switch (body->type) {
        case 1: {
            cCollFace *face = &body->u.board.face;

            if (!(face->kind & self->mask) || (face->attr & self->exclude)) {
                break;
            }
            cVec *q[4] = {
                &body->u.board.corner[D_0041D630[0]],
                &body->u.board.corner[D_0041D630[1]],
                &body->u.board.corner[D_0041D630[2]],
                &body->u.board.corner[D_0041D630[3]],
            };
            cVecOp normal;
            cVec *out = &normal;    /* one address for both calls (0x1313D4, 0x1313E8) */
            /* cVec_diff for the edges: with operator-, as in dirTo, 4 words differ (0x131384,
             * 0x13192C). */
            {
                cVecOp e1 = cVec_diff(*q[1], *q[0]);
                cVecOp e2 = cVec_diff(*q[3], *q[0]);

                sceVu0OuterProduct(out, &e1, &e2);
                sceVu0Normalize(out, out);
            }
            cVecOp dir[4];

            dirTo(&dir[0], *q[0], self->hitPos);
            dirTo(&dir[1], *q[1], self->hitPos);
            dirTo(&dir[2], *q[2], self->hitPos);
            dirTo(&dir[3], *q[3], self->hitPos);
            if (sceVu0InnerProduct(&normal, &dir[0]) >= 0.0f
                && sceVu0InnerProduct(&normal, &dir[1]) >= 0.0f
                && sceVu0InnerProduct(&normal, &dir[2]) >= 0.0f
                && sceVu0InnerProduct(&normal, &dir[3]) >= 0.0f) {
                break;
            }
            if (!SphereSquare(&self->hitPos, self->radius, q[0], q[1], q[2], q[3], &hit)) {
                break;
            }
            cVec push;
            float dx = self->hitPos.x - hit.x;
            float dz = self->hitPos.z - hit.z;
            float len = dx * dx + dz * dz;

            hit.y = self->center.y;
            sceVu0SubVector(&push, &hit, &self->hitPos);
            sceVu0ScaleVector(&push, &push, self->radius);
            FPU_SQRT_S(len, len);
            sceVu0DivVector(&push, &push, len);
            sceVu0SubVector(&push, &hit, &push);
            setXYZ(&self->hitPos, &push);
            recordHit(self, body, id, face);
            break;
        }
        case 2:
            for (unsigned int i = 0; i < 6; i++) {
                cCollFace *face = &body->u.box.face[i];

                if (!(face->kind & self->mask) || (face->attr & self->exclude)) {
                    continue;
                }
                cVec *q[4] = {
                    &body->u.box.corner[D_0041D640[i][0]],
                    &body->u.box.corner[D_0041D640[i][1]],
                    &body->u.box.corner[D_0041D640[i][2]],
                    &body->u.box.corner[D_0041D640[i][3]],
                };
                cVecOp normal;
                cVec *out = &normal;    /* as above (0x131844) */
                {
                    cVecOp e1 = cVec_diff(*q[1], *q[0]);
                    cVecOp e2 = cVec_diff(*q[3], *q[0]);

                    sceVu0OuterProduct(out, &e1, &e2);
                    sceVu0Normalize(out, out);
                }
                cVecOp dir[4];

                dirTo(&dir[0], *q[0], self->hitPos);
                dirTo(&dir[1], *q[1], self->hitPos);
                dirTo(&dir[2], *q[2], self->hitPos);
                dirTo(&dir[3], *q[3], self->hitPos);
                if (sceVu0InnerProduct(&normal, &dir[0]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &dir[1]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &dir[2]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &dir[3]) >= 0.0f) {
                    continue;
                }
                if (!SphereSquare(&self->hitPos, self->radius, q[0], q[1], q[2], q[3], &hit)) {
                    continue;
                }
                cVec push;
                float dx = self->hitPos.x - hit.x;
                float dz = self->hitPos.z - hit.z;
                float len = dx * dx + dz * dz;

                hit.y = self->center.y;
                sceVu0SubVector(&push, &hit, &self->hitPos);
                sceVu0ScaleVector(&push, &push, self->radius);
                FPU_SQRT_S(len, len);
                sceVu0DivVector(&push, &push, len);
                sceVu0SubVector(&push, &hit, &push);
                setXYZ(&self->hitPos, &push);
                recordHit(self, body, id, face);
            }
            break;
        }
    }
}
}
