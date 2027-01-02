/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionScroll.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"

/* Test the n triangles listed from tri on with the ball (jal at 0x1324D8); cGrid_testRun in
 * 0012ed60.cc calls func_0012F750 instead. */
static __inline__ void cGrid_testBallRun(cCollisionScroll *self, unsigned short *tri,
                                         unsigned int n)
{
    while (n-- != 0) {
        cCollisionScroll_testBallTri(self, *tri++);
    }
}

/* Search the stage's collision for a ball of that radius round pos: the triangles of the grid
 * cells its box covers, then the collision bodies. Returns 0 at once with no stage loaded or when
 * func_0012F288 finds no cell. Otherwise returns nonzero on a hit, and then gives the pushed-out
 * position in outPos and the number of faces put in hitFaces in *outCount (each optional). While
 * bit 0x8000000 of D_00747A2C.flags is set, the ball is then drawn at pos, red after a hit and
 * blue otherwise. */
__attribute__((section(".text.cCollisionScroll_searchBall")))
int cCollisionScroll_searchBall(cCollisionScroll *self, struct cGameObj *id, cVec *pos,
                                float radius, cVec *outPos, int mask, int exclude, void *hitFaces,
                                int room, unsigned int *outCount)
{
    cVec lo;
    cVec hi;

    if (self->data == 0) {
        return 0;
    }
    self->mask = mask;
    self->exclude = exclude;
    self->hitFaces = hitFaces;
    self->room = room;
    self->hitCount = 0;
    self->hit = 0;
    cVec_copy3(&self->center, pos);
    cVec_copy3(&self->hitPos, &self->center);
    self->radius = radius;
    cVec_set4(&lo, self->center.x - radius, self->center.y - radius, self->center.z - radius,
              1.0f);
    cVec_set4(&hi, self->center.x + radius, self->center.y + radius, self->center.z + radius,
              1.0f);
    if (func_0012F288(self, &lo, &hi) == 0) {
        return 0;
    }
    func_0012F4C8(self, self->lo[0], self->hi[0], self->lo[1], self->hi[1], self->lo[2],
                  self->hi[2], self->mask);
    /* A block of its own: with these declared at the top of the function, 5 words differ
     * (of 241). */
    {
        /* b is an array: with two scalars, 80 words differ (of 241). */
        unsigned int b[2];
        unsigned int y;
        unsigned int z;
        unsigned int x;

        /* The casts keep -Wall quiet: lo and hi are int, and retail compares them unsigned
         * (sltu at 0x132318, 0x132344, 0x132368). */
        for (y = self->lo[0]; y <= (unsigned int)self->hi[0]; y++) {
            b[0] = y * self->num[1] * self->num[2];
            for (z = self->lo[1]; z <= (unsigned int)self->hi[1]; z++) {
                b[1] = z * self->num[2];
                for (x = self->lo[2]; x <= (unsigned int)self->hi[2]; x++) {
                    cGridCell *cell = &self->cells[b[0] + b[1] + x];
                    unsigned short *list;

                    if (cell->first == 0xFFFFFFFF) {
                        continue;
                    }
                    list = &self->index[cell->first];
                    if (self->mask & 1) {
                        cGrid_testBallRun(self, list, cell->count[0]);
                    }
                    if (self->mask & 2) {
                        cGrid_testBallRun(self, cGrid_runAt(list, cell->count[0]), cell->count[1]);
                    }
                    if (self->mask & 4) {
                        cGrid_testBallRun(self,
                                          cGrid_runAt(cGrid_runAt(list, cell->count[0]),
                                                      cell->count[1]),
                                          cell->count[2]);
                    }
                }
            }
        }
    }
    func_001311A0(self, id);
    if (self->hit) {
        if (outPos) {
            cVec_copy3(outPos, &self->hitPos);
        }
        if (outCount) {
            *outCount = self->hitCount;
        }
    }
    if (D_00747A2C.flags & 0x8000000) {
        unsigned int color = 0x80FF0000;

        if (self->hit) {
            color = 0x800000FF;
        }
        Circle_line2(&self->center.x, self->radius, color, 1, 1);
    }
    return self->hit;
}
