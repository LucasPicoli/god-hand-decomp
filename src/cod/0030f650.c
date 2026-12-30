/* sn-2.95.3-136 matched TU. */
#include "godhand/cObj.h"
#include "godhand/cSceAtManager.h"
#include "godhand/sideCounter.h"
#include "godhand/ptrVec.h"

/* One pass over D_00754C30. A released object (objFlags bit 0x80000000) with COBJ_F_REMOVE is
 * dropped from the list for actor id 0 (and from D_00754C50 if it is there) or from the list for
 * the other ids, deleted through vtable slot 1 and erased from D_00754C30; any other released
 * one is aged. A suspended object is left alone. The rest get COBJ_F_MOVED, then vtable slot 3
 * when COBJ_F_SLOT3 is set, else slot 2 when func_002C3190 is nonzero for the byte at 0x2FD. */
__attribute__((section(".text.ObjTrans")))
void ObjTrans(void)
{
    void **it;

    for (it = D_00754C30.v->begin; it != D_00754C30.v->end;) {
        cObj *obj = *it;
        int flags = obj->objFlags;

        if (flags < 0) {
            if (flags & COBJ_F_REMOVE) {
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
                dead = *it;
                if (dead != 0)
                    CVCALL_FN(dead, 1, void (*)(void *, int))(CVCALL_THIS(dead, 1), 3);
                PtrVec_erase(D_00754C30.v, it);
            } else if (flags & COBJ_F_REMOVE_NEXT) {
                it++;
                obj->objFlags = flags | COBJ_F_REMOVE;
            } else {
                it++;
                obj->objFlags = flags | COBJ_F_REMOVE_NEXT;
            }
        } else if (flags & COBJ_F_SUSPEND) {
            it++;
        } else {
            obj->objFlags = flags | COBJ_F_MOVED;
            obj = *it;
            if (!(obj->objFlags & COBJ_F_SLOT3)) {
                if (func_002C3190((char *)&D_005FEA60, obj->unk2FD[0])) {
                    obj = *it;
                    CVCALL_FN(obj, 2, void (*)(void *))(CVCALL_THIS(obj, 2));
                }
            } else {
                CVCALL_FN(obj, 3, void (*)(void *))(CVCALL_THIS(obj, 3));
            }
            it++;
        }
    }
}
