/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionScroll.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* A board corner's x, y and z as an array, for the bounds loop: retail walks one pointer,
 * self + j * 16, and reads 0xC0, 0xC4 and 0xC8 from it (0x12D2E4..0x12D35C). Read as .x, .y and
 * .z: 138 for 127 instructions; through a float * local: 7 words differ (of 127). */
#define BOARD_CORNER_XYZ(self, j) (&(self)->u.board.corner[j].x)

/* Recompute a board's corners and bounds: the unit square scaled by the board's size, moved by the
 * owner's matrix and unk90 (flag bit 2) or by pos and rot, then by unk70 in either case. */
__attribute__((section(".text.func_0012D1A8")))
void func_0012D1A8(cCollisionScrollSolid *self)
{
    float m[4][4];
    cVec *c;
    int i;
    int j;                              /* sharing i: 3 words differ (of 127) */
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
    for (i = 0; i < 4; i++) {
        c = &self->u.board.corner[i];   /* indexed at each use: 141 for 127 instructions */
        c->x = D_00462F00[i].x * self->u.board.size[0];
        c->y = D_00462F00[i].y * self->u.board.size[1];
        c->z = 0.0f;
        cVec_applyMatrix(c, m);
    }
    cVec_copy3(&self->min, self->u.board.corner);
    cVec_copy3(&self->max, &self->min);
    /* The bound is named first: with the corner first in all six tests, 12 words differ. */
    for (j = 1; j < 4; j++) {
        if (self->min.x > BOARD_CORNER_XYZ(self, j)[0]) self->min.x = BOARD_CORNER_XYZ(self, j)[0];
        if (self->min.y > BOARD_CORNER_XYZ(self, j)[1]) self->min.y = BOARD_CORNER_XYZ(self, j)[1];
        if (self->min.z > BOARD_CORNER_XYZ(self, j)[2]) self->min.z = BOARD_CORNER_XYZ(self, j)[2];
        if (self->max.x < BOARD_CORNER_XYZ(self, j)[0]) self->max.x = BOARD_CORNER_XYZ(self, j)[0];
        if (self->max.y < BOARD_CORNER_XYZ(self, j)[1]) self->max.y = BOARD_CORNER_XYZ(self, j)[1];
        if (self->max.z < BOARD_CORNER_XYZ(self, j)[2]) self->max.z = BOARD_CORNER_XYZ(self, j)[2];
    }
}
