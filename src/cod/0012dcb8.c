/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionScroll.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* A box corner's x, y and z as an array, for the bounds loop: retail walks one pointer,
 * self + j * 16, and reads 0x110, 0x114 and 0x118 from it (0x12DE04..0x12DE7C). Read as .x, .y
 * and .z: 142 for 131 instructions; through a float * local: 7 words differ (of 131). */
#define BOX_CORNER_XYZ(self, j) (&(self)->u.box.corner[j].x)

/* Recompute a box's corners and bounds: the unit cube scaled by the box's extent, moved by the
 * owner's matrix and unk90 (flag bit 2) or by pos and rot, then by unk70 in either case. */
__attribute__((section(".text.cCollisionScrollSolid_updateBox")))
void cCollisionScrollSolid_updateBox(cCollisionScrollSolid *self)
{
    float m[4][4];
    cVec *c;
    int i;
    int j;                              /* sharing i: 13 words differ (of 131) */
    long flags;                         /* lwu, dsra; as an int, 2 words differ */

    flags = self->flags;
    if ((flags >> 2 & 1) == 1) {
        MtxMulRotVec(m[0], self->mtx, &self->unk90, 0);
        MtxMulTransVec(m[0], m[0], &self->unk70.x);
    } else {
        MtxInitTransVec(m[0], &self->pos.x);
        MtxMulRotVec(m[0], m[0], &self->rot, 0);
        MtxMulTransVec(m[0], m[0], &self->unk70.x);
    }
    for (i = 0; i < 8; i++) {
        c = &self->u.box.corner[i];   /* indexed at each use: 145 for 131 instructions */
        /* Three stores: retail stores x before it loads y (0x12DD84, 0x12DD88). With vec3_set,
         * 14 words differ (of 131). */
        c->x = D_00462F40[i].x * self->u.box.extent.x;
        c->y = D_00462F40[i].y * self->u.box.extent.y;
        c->z = D_00462F40[i].z * self->u.box.extent.z;
        cVec_applyMatrix(c, m);
    }
    cVec_copy3(&self->min, self->u.box.corner);
    cVec_copy3(&self->max, &self->min);
    /* The bound is named first: with the corner first in the min tests, 6 words differ. */
    for (j = 1; j < 8; j++) {
        if (self->min.x > BOX_CORNER_XYZ(self, j)[0]) self->min.x = BOX_CORNER_XYZ(self, j)[0];
        if (self->min.y > BOX_CORNER_XYZ(self, j)[1]) self->min.y = BOX_CORNER_XYZ(self, j)[1];
        if (self->min.z > BOX_CORNER_XYZ(self, j)[2]) self->min.z = BOX_CORNER_XYZ(self, j)[2];
        if (self->max.x < BOX_CORNER_XYZ(self, j)[0]) self->max.x = BOX_CORNER_XYZ(self, j)[0];
        if (self->max.y < BOX_CORNER_XYZ(self, j)[1]) self->max.y = BOX_CORNER_XYZ(self, j)[1];
        if (self->max.z < BOX_CORNER_XYZ(self, j)[2]) self->max.z = BOX_CORNER_XYZ(self, j)[2];
    }
}
