/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, the body is 331 instructions against retail's 329, also with each
 * loop counter scoped to its own block. */
extern "C" {

#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGrid.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* The run that starts n entries after list. Written out at its call, 1 word differs (of 329). */
static __inline__ unsigned short *cGrid_runAt(unsigned short *list, unsigned int n)
{
    return list + n;
}

/* Test the n triangles listed from list[start] on. With a pointer to the run in place of list
 * and start, 3 words differ (of 329). */
static __inline__ void cGrid_testRun(cGrid *self, unsigned short *list, unsigned int start,
                                     unsigned int n)
{
    unsigned short *tri = list + start;

    while (n-- != 0) {
        func_0012F750(self, *tri++);
    }
}

__attribute__((section(".text.func_0012ED60")))
int func_0012ED60(struct cCollisionScroll *db, cVec *from, cVec *to, cVec *hit, cVec *normal,
                  int mask, int exclude, void *hitFaces, int room, unsigned int *count, int *ids,
                  unsigned int idMax, unsigned int *idCount, unsigned char single)
{
    /* D_005CAE50 is declared a cCollisionScroll (00308da8.c:17); cGrid names the grid fields
     * read here. */
    cGrid *self = (cGrid *)db;

    if (db->data == 0) {
        return 0;
    }
    cVec_copy3(&self->from, from);
    cVec_copy3(&self->segFrom, &self->from);
    cVec_copy3(&self->to, to);
    cVec_copy3(&self->segTo, &self->to);
    /* dir = unit(segTo - segFrom), each result through its return slot. Without r, 8 words
     * differ (of 329). */
    {
        cVec ret;
        cVec diff;
        cVec *r = &diff;

        {
            cVec tmp;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &self->segTo, &self->segFrom);
            CVEC_COPY(diff, &tmp);
        }
        {
            cVec u;

            cVec_unitOf(&u, r);
            CVEC_COPY(ret, &u);
        }
        cVec_copy3(&self->dir, &ret);
    }
    self->mask = mask;
    /* The squared length is computed before the stores below it: with it after them, 44 words
     * differ (of 329). */
    {
        float dx = from->x - to->x;
        float dy = from->y - to->y;
        float dz = from->z - to->z;
        float d2 = dx * dx + dy * dy + dz * dz;

        self->hitFaces = hitFaces;
        self->single = single;
        self->exclude = exclude;
        self->hitCount = 0;
        self->hit = 0;
        self->room = room;
        self->dist = d2;
        self->best = d2;
    }
    if (func_0012F288(self, &self->segFrom, &self->segTo) == 0) {
        return 0;
    }
    /* func_0012F4C8's definition takes char * (src/cod/0012f4c8.c:125). */
    func_0012F4C8((char *)self, self->lo[0], self->hi[0], self->lo[1], self->hi[1], self->lo[2],
                  self->hi[2], self->mask);
    /* b is an array, and its block runs through the outputs: with two scalars, or with the block
     * closed after the loops, 328 for 329 instructions. The casts keep -Wall quiet: lo and hi
     * are int (src/cod/0012f288.c:17 clamps them signed), and retail compares them unsigned
     * (sltu at 0x12EF98, 0x12EFC4, 0x12EFE8). */
    {
        unsigned int b[2];

        for (unsigned int y = self->lo[0]; y <= (unsigned int)self->hi[0]; y++) {
            b[0] = y * self->num[1] * self->num[2];
            for (unsigned int z = self->lo[1]; z <= (unsigned int)self->hi[1]; z++) {
                b[1] = z * self->num[2];
                for (unsigned int x = self->lo[2]; x <= (unsigned int)self->hi[2]; x++) {
                    cGridCell *cell = &self->cells[b[0] + b[1] + x];
                    unsigned short *list;

                    if (cell->first == 0xFFFFFFFF) {
                        continue;
                    }
                    list = &self->index[cell->first];
                    if (self->mask & 1) {
                        cGrid_testRun(self, list, 0, cell->count[0]);
                    }
                    if (self->mask & 2) {
                        cGrid_testRun(self, list, cell->count[0], cell->count[1]);
                    }
                    /* With list + count[0] + count[1] as the start, 10 words differ (of 329). */
                    if (self->mask & 4) {
                        cGrid_testRun(self, cGrid_runAt(list, cell->count[0]), cell->count[1],
                                      cell->count[2]);
                    }
                }
            }
        }
        func_00130700(self, ids, idMax, idCount);
        if (self->hit) {
            if (hit) {
                cVec_copy3(hit, &self->hitPos);
            }
            if (normal) {
                cVec n;

                {
                    cVec u;

                    cVec_unitOf(&u, &self->hitNormal);
                    CVEC_COPY(n, &u);
                }
                cVec_copy3(normal, &n);
            }
            if (count) {
                *count = self->hitCount;
            }
        }
    }
    return self->hit;
}

}
