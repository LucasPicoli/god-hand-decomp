#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/cDamageUnit.h"

__attribute__((section(".text.func_002BB2D8")))
void func_002BB2D8(cCollisionShape *n)
{
    long t;

    if (capVu0LengthSq(&n->ofs.x) != 0.0f || capVu0LengthSq(&n->rot.x) != 0.0f) {
        n->flags |= 1;
        t = n->flags;
        if ((t >> 1) % 2UL == 1) {
            /* casts: the matrices are float[4][4] here, unk70 is a cMatrix * and pos a cVec * */
            n->unk70 = (struct cMatrix *)n->world_mtx;
            n->pos = (cVec *)n->world_mtx[3];
        } else {
            /* casts: as above */
            n->pos = (cVec *)n->local[3];
            n->unk70 = (struct cMatrix *)n->local;
        }
    } else {
        n->flags &= ~1;
        /* casts: mtx, the matrix followed, is a const cMatrix *; its row 3 is the position */
        n->pos = (cVec *)((float (*)[4])n->mtx)[3];
        n->unk70 = (struct cMatrix *)n->mtx;
    }
    MtxInitRotVec(n->local[0], &n->rot, 0);
    CopyVec3ToField30_147C40(n->local[0], &n->ofs);
}
