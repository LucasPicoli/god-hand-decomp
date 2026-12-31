/* sn-2.95.3-136 matched TU. */
/* SN C++ for cVecCtor: retail constructs the vectors, the array of four by a loop counting 3
 * down to -1 (0x12F880..0x12F894). */
#include "godhand/cVecCtor.h"

extern "C" {

#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVecType.h"
#include "godhand/sceVu0.h"

/* The segment search's test of mesh triangle tri. Returns at once when the entry is off or already
 * tested, else marks it tested; returns when its face has an excluded attribute, when the segment
 * doesn't run against its normal, when its bounds miss the segment's box or when the segment
 * doesn't cross it. A crossing is added to hitFaces when given: in slot 0 with single set, else
 * while there is room. One no farther than the best so far is kept as hitPos and hitNormal, and
 * with single set it also ends the segment there. hit is set for any crossing. */
__attribute__((section(".text.func_0012F750")))
void func_0012F750(cCollisionScroll *self, int tri)
{
    ScrollEntry *entry = &self->entries[tri];
    cCollFace *face = &self->groups[entry->group];
    const cCollVtx *vtx;

    if (entry->flags & (COLLSCROLL_ENTRY_OFF | COLLSCROLL_ENTRY_TESTED)) {
        return;
    }
    entry->flags |= COLLSCROLL_ENTRY_TESTED;
    if (face->attr & self->exclude) {
        return;
    }
    cVecCtor n;

    n.x = self->normals[entry->normal].x;
    n.y = self->normals[entry->normal].y;
    n.z = self->normals[entry->normal].z;
    if (sceVu0InnerProduct(&self->dir, &n) >= 0.0f) {
        return;
    }

    int i0 = entry->v[0];
    int i1 = entry->v[1];
    int i2 = entry->v[2];
    int i3 = entry->v[3];
    cVecCtor pts[4];
    cVecCtor hit;
    int corner[4] = { i0, i1, i2, i3 };
    unsigned short b = entry->bounds;
    cVecCtor lo;
    cVecCtor hi;
    int found;

    lo.x = self->verts[corner[b & 3]].x;
    hi.x = self->verts[corner[(b >> 2) & 3]].x;
    lo.y = self->verts[corner[(b >> 4) & 3]].y;
    hi.y = self->verts[corner[(b >> 6) & 3]].y;
    lo.z = self->verts[corner[(b >> 8) & 3]].z;
    hi.z = self->verts[corner[(b >> 10) & 3]].z;
    cVec_copy3(&self->boxMin, &self->from);
    cVec_copy3(&self->boxMax, &self->to);
    func_00133948(self, &self->boxMin, &self->boxMax);
    if (!func_00133408(self, &lo.x, &hi.x, &self->boxMin.x, &self->boxMax.x)) {
        return;
    }
    /* One pointer, set before each copy: retail forms each corner's address in $v0 just before
     * reading it (0x12F9FC, 0x12FA14, 0x12FA38). With &self->verts[..] passed directly, 46 words
     * differ (of 307). */
    vtx = &self->verts[i0];
    cVec_fromVtx(&pts[0], vtx);
    vtx = &self->verts[i1];
    cVec_fromVtx(&pts[1], vtx);
    vtx = &self->verts[i2];
    cVec_fromVtx(&pts[2], vtx);
    /* The cast: retail loads one byte of flags here (lbu, 0x12FA58); without it, 1 word differs
     * (of 307). */
    if (!((unsigned char)entry->flags & COLLSCROLL_ENTRY_QUAD)) {
        found = func_00136458(&self->from, &self->to, pts, &hit);
    } else {
        vtx = &self->verts[i3];
        cVec_fromVtx(&pts[3], vtx);
        found = HitProbe_probeHitPoint(&self->from, &self->to, pts, &n, &hit.x);
    }
    if (!found) {
        return;
    }
    if (self->hitFaces != 0) {
        /* The casts: hitFaces is void * so that each caller can pass its own record type. */
        if (self->single) {
            ((cCollFace **)self->hitFaces)[0] = face;
            self->hitCount = 1;
        } else if (self->room != 0) {
            ((cCollFace **)self->hitFaces)[self->hitCount] = face;
            self->hitCount++;
            self->room--;
        }
    }
    /* A pointer to hit: its y and z are read through $s0, which holds its address (0x12FA68,
     * 0x12FAD4, 0x12FB40). With &hit passed directly, 10 words differ (of 307). */
    cVec *h = &hit;

    self->dist = cVec_distSq(&self->from, h);
    if (self->dist <= self->best) {
        cVec_copy3(&self->hitNormal, &n);
        self->best = self->dist;
        cVec_copy3(&self->hitPos, &hit);
        if (self->single) {
            cVec_copy3(&self->to, &self->hitPos);
        }
    }
    self->hit = 1;
}

}
