/* sn-2.95.3-136 matched TU. */
/* SN C++ for cVecCtor: retail constructs the vectors, the arrays by loops counting down to -1
 * (0x12FCD8, 0x12FFF8, 0x130300). */
#include "godhand/cVecCtor.h"

extern "C" {

#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* *d = *s with x, y and z only, and no test for d being s: the store to hitPos has none
 * (0x130674..0x130688). With cVec_copy3, 697 for 696 instructions. */
static __inline__ void cVec_copyXYZ(cVec *d, const cVec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* cVec e = *a - vtx[0]; a local macro, as inline functions change the stack frame. Retail forms
 * the addresses of the temporary, of a and of e before the temporary is zeroed
 * (0x12FF70..0x12FF7C). The closest macro in cVec.h, CVEC_INIT_SUB_SPLIT_BOUND, reads the
 * temporary by name, not through a pointer: with it, 51 words differ (of 696). */
#define EDGE(e, a) \
    { \
        cVec tmp; \
        cVec *tp = &tmp; \
        cVec *p1 = (a); \
        cVec *out = &(e); \
\
        VU0_SQC2_VF0_MEM(&tmp, 0); \
        VU0_VSUB_XYZ_MEM(&tmp, 0, p1, &vtx[0]); \
        VU0_LQC2(4, tp, 0); \
        VU0_SQC2_MEM(4, out, 0); \
    }

/* n = the cross product of the edges from vtx[0] to vtx[1] and to vtx[third]. np: retail copies
 * &n to a second register as it calls sceVu0OuterProduct (0x12FFCC) and passes that copy to the
 * inner products (0x1301C0). With &(n) passed directly, 102 words differ (of 696). */
#define FACE_CROSS(n, third) \
    { \
        cVec e1; \
        cVec *np = &(n); \
\
        EDGE(e1, &vtx[1]); \
        { \
            cVec e2; \
\
            EDGE(e2, &vtx[third]); \
            sceVu0OuterProduct(np, &e1, &e2); \
        } \
    }

/* dst = the unit vector from the ball's centre to corner, zero when they coincide: a difference
 * (diff) and its unit vector (ret), each built in a temporary and copied out. The split into
 * blocks is our guess. With cVec_unitOf for the second block, 693 for 696 instructions. */
#define DIR_FROM(dst, corner) \
    { \
        cVec ret; \
\
        { \
            cVec diff; \
\
            { \
                cVec tmp; \
\
                VU0_SQC2_VF0_MEM(&tmp, 0); \
                VU0_VSUB_XYZ_MEM(&tmp, 0, &(corner), &self->hitPos); \
                CVEC_COPY(diff, &tmp); \
            } \
            { \
                cVec u; \
                float len; \
                float inv; \
\
                VU0_SQC2_VF0_MEM(&u, 0); \
                len = Tramp_001F7DF8_00101E28(&diff); \
                if (len > 0.0f) { \
                    inv = 1.0f / len; \
                    u.x = diff.x * inv; \
                    u.y = diff.y * inv; \
                    u.z = diff.z * inv; \
                    u.w = diff.w; \
                } \
                CVEC_COPY(ret, &u); \
            } \
        } \
        cVec_copy3(&(dst), &ret); \
    }

/* The ball search's test of mesh triangle or quad tri (cCollisionScroll_searchBall calls it,
 * 0x1323E0).
 * Returns at once when the entry is off or already tested, else marks it tested; returns when its
 * face has an excluded attribute, when func_0012F288 finds no cells for the ball's box, when the
 * entry's bounds miss the box of the search, when no direction from the centre to a corner is
 * against the normal or when the ball doesn't touch it. The cells are loaded again when the box's
 * cells changed (func_0012F4C8). On a touch, sets hitPos at radius from the touch point at
 * center's height (the distance measured in x and z), logs the face while there is room and sets
 * hit. */
__attribute__((section(".text.cCollisionScroll_testBallTri")))
void cCollisionScroll_testBallTri(cCollisionScroll *self, int tri)
{
    ScrollEntry *entry = &self->entries[tri];
    cCollFace *face = &self->groups[entry->group];

    if (entry->flags & (COLLSCROLL_ENTRY_OFF | COLLSCROLL_ENTRY_TESTED)) {
        return;
    }
    entry->flags |= COLLSCROLL_ENTRY_TESTED;
    if (face->attr & self->exclude) {
        return;
    }
    int i0 = entry->v[0];
    int i1 = entry->v[1];
    int i2 = entry->v[2];
    int i3 = entry->v[3];
    cVecCtor vtx[4];
    const cCollVtx *src;
    int corner[4] = { i0, i1, i2, i3 };
    unsigned short b = entry->bounds;
    cVecCtor amin;
    cVecCtor amax;
    cVec bmin;
    cVec bmax;

    amin.x = self->verts[corner[b & 3]].x;
    amax.x = self->verts[corner[(b >> 2) & 3]].x;
    amin.y = self->verts[corner[(b >> 4) & 3]].y;
    amax.y = self->verts[corner[(b >> 6) & 3]].y;
    amin.z = self->verts[corner[(b >> 8) & 3]].z;
    amax.z = self->verts[corner[(b >> 10) & 3]].z;
    {
        float r = self->radius;
        int lo0 = self->lo[0];
        int hi0 = self->hi[0];
        int lo1 = self->lo[1];
        int hi1 = self->hi[1];
        int lo2 = self->lo[2];
        int hi2 = self->hi[2];

        cVec_set4(&bmin, self->hitPos.x - r, self->hitPos.y - r, self->hitPos.z - r, 1.0f);
        cVec_set4(&bmax, self->hitPos.x + r, self->hitPos.y + r, self->hitPos.z + r, 1.0f);
        if (!func_0012F288(self, &bmin, &bmax)) {
            return;
        }
        if (lo0 != self->lo[0] || hi0 != self->hi[0] || lo1 != self->lo[1]
            || hi1 != self->hi[1] || lo2 != self->lo[2] || hi2 != self->hi[2]) {
            func_0012F4C8(self, self->lo[0], self->hi[0], self->lo[1], self->hi[1],
                          self->lo[2], self->hi[2], self->mask);
        }
    }
    if (!func_00133408(self, &amin.x, &amax.x, &self->boxMin.x, &self->boxMax.x)) {
        return;
    }
    /* One pointer, set before each copy: retail forms each corner's address just before reading it
     * (0x12FEF8, 0x12FF10, 0x12FF34). With &self->verts[..] passed directly, 67 words differ
     * (of 696). */
    src = &self->verts[i0];
    cVec_fromVtx(&vtx[0], src);
    src = &self->verts[i1];
    cVec_fromVtx(&vtx[1], src);
    src = &self->verts[i2];
    cVec_fromVtx(&vtx[2], src);
    {
        cVecCtor n;
        cVecCtor hit;
        int found;

        /* The cast: retail loads one byte of flags here (lbu, 0x12FF5C); without it, 1 word
         * differs (of 696). */
        if (!((unsigned char)entry->flags & COLLSCROLL_ENTRY_QUAD)) {
            FACE_CROSS(n, 2);
            sceVu0Normalize(&n, &n);
            {
                cVecCtor d[3];

                DIR_FROM(d[0], vtx[0]);
                DIR_FROM(d[1], vtx[1]);
                DIR_FROM(d[2], vtx[2]);
                if (sceVu0InnerProduct(&n, &d[0]) >= 0.0f
                    && sceVu0InnerProduct(&n, &d[1]) >= 0.0f
                    && sceVu0InnerProduct(&n, &d[2]) >= 0.0f) {
                    return;
                }
            }
            found = SphereTriangle(&self->hitPos, self->radius, &vtx[0], &vtx[1], &vtx[2], &hit);
        } else {
            src = &self->verts[i3];
            cVec_fromVtx(&vtx[3], src);
            FACE_CROSS(n, 3);
            sceVu0Normalize(&n, &n);
            {
                cVecCtor d[4];

                DIR_FROM(d[0], vtx[0]);
                DIR_FROM(d[1], vtx[1]);
                DIR_FROM(d[2], vtx[2]);
                DIR_FROM(d[3], vtx[3]);
                if (sceVu0InnerProduct(&n, &d[0]) >= 0.0f
                    && sceVu0InnerProduct(&n, &d[1]) >= 0.0f
                    && sceVu0InnerProduct(&n, &d[2]) >= 0.0f
                    && sceVu0InnerProduct(&n, &d[3]) >= 0.0f) {
                    return;
                }
            }
            found = SphereSquare(&self->hitPos, self->radius, &vtx[0], &vtx[1], &vtx[2], &vtx[3],
                                 &hit);
        }
        if (found) {
            cVec v;
            float dx = self->hitPos.x - hit.x;
            float dz = self->hitPos.z - hit.z;
            float len = dx * dx + dz * dz;

            hit.y = self->center.y;
            sceVu0SubVector(&v, &hit, &self->hitPos);
            sceVu0ScaleVector(&v, &v, self->radius);
            FPU_SQRT_S(len, len);
            sceVu0DivVector(&v, &v, len);
            sceVu0SubVector(&v, &hit, &v);
            cVec_copyXYZ(&self->hitPos, &v);
            if (self->hitFaces != 0) {
                /* The cast: room is compared unsigned (sltu, 0x1306A0). */
                if (self->hitCount < (unsigned int)self->room) {
                    /* hitFaces is void * so each caller can pass its own record type. */
                    ((cCollFace **)self->hitFaces)[self->hitCount] = face;
                    self->hitCount++;
                }
            }
            self->hit = 1;
        }
    }
}

}
