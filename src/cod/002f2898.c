/* sn-2.95.3-136: func_002F2898, sets up a sweep effect node from its spawn record: the shape, the
 * number of steps, the height and extent, and the start position. */
#include "godhand/espSweep.h"
#include "godhand/globals.h"
#include "godhand/cObjBaseFn.h"

extern int func_0031D098(void *work);

static inline void setVec4(cVec *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = 1.0f;
}

__attribute__((section(".text.func_002F2898")))
int func_002F2898(EspSweepNode *a)
{
    espSpawn *p = a->anim.data;
    cVec v;
    int shape;

    a->height = p->ofsX;
    a->shape = p->u.sweep.shape;
    a->axis = p->u.sweep.axis;
    if (a->shape >= 3) {
        func_002D9F68(a, D_0044EED0, a->shape);
        return 0;
    }
    if (a->shape == 0)
        a->num = p->u.sweep.num + 1;
    else
        a->num = p->u.sweep.num;

    a->random = a->anim.data->u.sweep.random != 0;
    setVec4(&a->extent, a->anim.data->unk144[1], a->anim.data->unk144[2],
            a->anim.data->unk144[3]);

    if (a->anim.unk103 == -1)
        v = func_002B6310(&a->anim.base);
    else
        StoreVecFromFieldB0_2B6160(&v, a);
    cVec_copy3(&a->center, &v);

    if (a->random)
        a->seed = func_0031D098(&a->anim.seed);

    shape = a->shape;
    if (shape == 1 && a->num == 0) {
        func_002D9F68(a, D_0044EEE8, 0);
        a->num = shape;
    }
    return 1;
}
