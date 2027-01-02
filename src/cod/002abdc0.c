/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cIDBaseAnim.h"

/* Whether the source record has the flag. The helper is our guess; with the test written out in
 * func_002ABDC0, 159 for 162 instructions. */
static __inline__ int cIDBaseSrc_hasFlag(cIDBaseSrc *src, unsigned int flag)
{
    return (src->flags & flag) != 0;
}

/* The edge of a cell, n cells of num along, as a part of the texture. The helper is our guess. */
static __inline__ float cellEdge(int n, int num)
{
    return (float)n / num; /* (float): the quotient is a fraction */
}

/* One frame of an entry's texture cell animation. Does nothing when the source record lacks
 * IDSRC_FLAG_UV_ANIM or has uvStop set, or once the entry has IDENT_FLAG_ANIM_ON. The sheet has
 * uvCols by uvRows cells, and every uvRate frames the next one is put in f70 as its left, top,
 * right and bottom edge, in the order uvMode gives; b1D is cleared then. From one step after the
 * last cell on, IDENT_FLAG_ANIM_ON is set, which stops the animation, or cleared when the source
 * record has IDSRC_FLAG_UV_LOOP. The frame counter jit[0] goes up by one unless flag bit 5 is
 * set. */
__attribute__((section(".text.func_002ABDC0")))
void func_002ABDC0(cIDBaseObj *self, cIDBaseEnt *ent)
{
    cIDBaseSrc *src = ent->src;
    int total;
    int cell;
    int step;
    int fold;
    int col;
    int row;
    int loop;

    if ((src->flags & IDSRC_FLAG_UV_ANIM) == 0) {
        return;
    }
    if (ent->flags & IDENT_FLAG_ANIM_ON) {
        return;
    }
    if (src->uvStop != 0) {
        return;
    }
    total = src->uvCols * src->uvRows;
    if (ent->jit[0] % src->uvRate == 0) {
        self->b1D = 0;
        cell = 0;
        step = ent->jit[0] / src->uvRate % (total * total);
        fold = step;
        if (step >= total) {
            /* Retail subtracts the frame counter here, not the step (0x2ABE60). */
            fold = (total - 1) * 2 - ent->jit[0];
        }
        switch (src->uvMode) {
        case 0:
            cell = step;
            break;
        case 1:
            cell = fold;
            break;
        case 2:
            cell = total - 1 - step;
            break;
        case 3:
            cell = total - 1 - fold;
            break;
        }
        col = cell % src->uvCols;
        row = cell / src->uvCols % src->uvRows;
        ent->f70[0] = cellEdge(col, src->uvCols);
        ent->f70[2] = cellEdge(col + 1, src->uvCols);
        ent->f70[1] = cellEdge(row, src->uvRows);
        ent->f70[3] = cellEdge(row + 1, src->uvRows);
        loop = cIDBaseSrc_hasFlag(src, IDSRC_FLAG_UV_LOOP);
        switch (src->uvMode) {
        case 0:
        case 2:
            if (step >= total) {
                cIDBaseEnt_setFlag(ent, IDENT_FLAG_ANIM_ON, !loop);
            }
            break;
        case 1:
        case 3:
            if (step >= total * 2 - 1) {
                cIDBaseEnt_setFlag(ent, IDENT_FLAG_ANIM_ON, !loop);
            }
            break;
        }
    }
    /* Retail shifts the word with dsrl (0x2AC024). */
    if (!TestBitOf(ent->flags, 5)) {
        ent->jit[0]++;
    }
}
