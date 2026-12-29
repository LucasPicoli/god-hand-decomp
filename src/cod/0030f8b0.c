/* sn-2.95.3-136 matched TU. */
#include "godhand/cObj.h"
#include "godhand/newlibString.h"
#include "godhand/sideCounter.h"

/* The inlined g++ 2.x copy of [first, last) to result. A helper
 * of its own: written into PtrVec_erase, 125 for 121 instructions. */
static __inline__ void copy_tail(void **first, void **last, void **result)
{
    func_003A51F4(result, first, (last - first) * sizeof(void *));
}

/* The inlined vector::erase of one entry: copy the tail down, then drop the end. */
static __inline__ void PtrVec_erase(PtrVec *v, void **pos)
{
    if (pos + 1 != v->end)
        copy_tail(pos + 1, v->end, pos);
    --v->end;
}

/* One pass over D_00754C30. An object with objFlags bit 0x80000000 clear goes to ReleaseObj
 * and is looked at again. One with COBJ_F_REMOVE is dropped from the list for actor id 0
 * (and from D_00754C50 if it is there) or from the list for the other ids, deleted through
 * vtable slot 1 and erased from D_00754C30. Any other is aged: COBJ_F_REMOVE_NEXT gets
 * COBJ_F_REMOVE added, and one with neither gets COBJ_F_REMOVE_NEXT. */
__attribute__((section(".text.func_0030F8B0")))
void func_0030F8B0(void)
{
    void **it;

    for (it = D_00754C30.v->begin; it != D_00754C30.v->end;) {
        cObj *obj = *it;

        if (obj->objFlags < 0) {
            if (obj->objFlags & COBJ_F_REMOVE) {
                void **pos;
                cObj *dead;

                if (obj->actorId == 0) {
                    PtrVec_erase(D_00754C38.list.v,
                                 func_00312DB8(D_00754C38.list.v->begin, D_00754C38.list.v->end,
                                               it, 0));
                    pos = func_00312DB8(D_00754C50.v->begin, D_00754C50.v->end, it, 0);
                    if (pos < D_00754C50.v->end)
                        PtrVec_erase(D_00754C50.v, pos);
                } else {
                    PtrVec_erase(D_00754C58.v,
                                 func_00312DB8(D_00754C58.v->begin, D_00754C58.v->end, it, 0));
                }
                /* A local of its own: stored back into obj, 12 words differ. */
                dead = *it;
                if (dead != 0)
                    CVCALL_FN(dead, 1, void (*)(void *, int))(CVCALL_THIS(dead, 1), 3);
                PtrVec_erase(D_00754C30.v, it);
            } else if (obj->objFlags & COBJ_F_REMOVE_NEXT) {
                /* An it++ in each arm: one after an inner if/else leaves 2 words that differ. */
                obj->objFlags |= COBJ_F_REMOVE;
                it++;
            } else {
                obj->objFlags |= COBJ_F_REMOVE_NEXT;
                it++;
            }
        } else {
            ReleaseObj(obj);
        }
    }
}
