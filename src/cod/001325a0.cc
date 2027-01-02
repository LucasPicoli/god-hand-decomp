/* sn-2.95.3-136 matched TU. */
/* C++: tmp leaves its stack slot when its block ends, and a line array takes it (0x1328B0). */
extern "C" {

#include "godhand/cCollisionScroll.h"
#include "godhand/cVec.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"

/* The record of the group that entry id belongs to. The inline is our guess: with the lookup
 * written in place, 15 words differ (of 263). */
static __inline__ cCollFace *cScroll_group(cCollisionScroll *self, int id)
{
    return &self->groups[self->entries[id].group];
}

/* Draw the outlines of the faces listed for the grid cell that holds pos, coloured by the kind
 * bits of each face's group: mask 2 white, else 1 blue, else 4 yellow, else red. Draws
 * nothing while bit 0x8000000 of D_00747A2C.flags is clear, with no stage loaded, with pos
 * outside the stage's bounds or in an empty cell. */
__attribute__((section(".text.func_001325A0")))
void func_001325A0(cCollisionScroll *self, cVec *pos)
{
    cVec d;

    if (!(D_00747A2C.flags & 0x8000000) || self->data == 0) {
        return;
    }
    if (pos->x < self->min.x || pos->y < self->min.y || pos->z < self->min.z
        || self->max.x < pos->x || self->max.y < pos->y || self->max.z < pos->z) {
        return;
    }
    {
        cVec tmp;

        CVEC_INIT_SUB_SPLIT_COPY(d, tmp, pos, &self->min);
    }
    int ix = d.x / self->cell.x;
    int iy = d.y / self->cell.y;
    int iz = d.z / self->cell.z;
    cGridCell *cell = &self->cells[(ix * self->num[1] + iy) * self->num[2] + iz];

    if (cell->first == 0xFFFFFFFF) {
        return;
    }
    unsigned int n = cell->count[0] + cell->count[1] + cell->count[2];
    unsigned short *list = &self->index[cell->first];

    for (unsigned int i = 0; i < n; list++, i++) {
        int kind = cScroll_group(self, *list)->kind;
        unsigned int color = 0x800000FF;

        if (kind & 2) {
            color = 0x80FFFFFF;
        } else if (kind & 1) {
            color = 0x80FF0000;
        } else if (kind & 4) {
            color = 0x8000FFFF;
        }
        ScrollEntry *entry = &self->entries[*list];
        unsigned short i0 = entry->v[0];
        unsigned short i1 = entry->v[1];
        unsigned short i2 = entry->v[2];
        unsigned short i3 = entry->v[3];
        /* A byte: retail reads only the low one (lbu 0x1327C8). */
        unsigned char flags = entry->flags;

        if (!(flags & COLLSCROLL_ENTRY_QUAD)) {
            cVec line[4];
            /* The four vertices' constructors (the loop at 0x132800). */
            cVec *v = line;
            int k = 3;

            do {
                CVEC_ZERO(*v);
                v++;
            } while (--k != -1);
            cVec_fromVtx(&line[0], &self->verts[i0]);
            cVec_fromVtx(&line[1], &self->verts[i1]);
            cVec_fromVtx(&line[2], &self->verts[i2]);
            cVec_fromVtx(&line[3], &self->verts[i0]);
            Draw_Line2(line, 4, color, 1);
        } else {
            cVec line[5];
            cVec *v = line;
            int k = 4;

            do {
                CVEC_ZERO(*v);
                v++;
            } while (--k != -1);
            cVec_fromVtx(&line[0], &self->verts[i0]);
            cVec_fromVtx(&line[1], &self->verts[i1]);
            cVec_fromVtx(&line[2], &self->verts[i2]);
            cVec_fromVtx(&line[3], &self->verts[i3]);
            cVec_fromVtx(&line[4], &self->verts[i0]);
            Draw_Line2(line, 5, color, 1);
        }
    }
}

}
