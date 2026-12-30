/* include/godhand/ptrVec.h - the object pointer lists (sn code at 0x2DB0D0, 0x30FCC0, 0x3129D0).
 *
 * Each list is a handle holding a pointer to a growable vector of object
 * pointers. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_PTRVEC_H
#define GODHAND_PTRVEC_H

#include "godhand/newlibString.h"

/* The alignment the vectors and their storage are allocated with. */
#define PTRVEC_ALIGN 0x10

typedef struct PtrVec {
    int unk00;
    void **begin;                       /* 0x04 */
    void **end;                         /* 0x08 one past the last entry */
    void **cap;                         /* 0x0C one past the storage */
} PtrVec;

typedef struct PtrVecRef {
    PtrVec *v;                          /* 0 until the list is allocated */
} PtrVecRef;

/* Run func_003128B0 on the four global lists and func_002A9528 on D_00754C20 and D_00754C10
 * (0030f5f0.c). */
void func_0030F5F0(void);

/* The inlined g++ 2.x copy of [first, last) to result. A helper
 * of its own: written into PtrVec_erase, func_0030F8B0 is 125 for 121 instructions. */
static __inline__ void PtrVec_copyTail(void **first, void **last, void **result)
{
    func_003A51F4(result, first, (last - first) * sizeof(void *));
}

/* The inlined vector::erase of one entry: copy the tail down, then drop the end. */
static __inline__ void PtrVec_erase(PtrVec *v, void **pos)
{
    if (pos + 1 != v->end)
        PtrVec_copyTail(pos + 1, v->end, pos);
    --v->end;
}

/* Entries in the list; 0 before it is allocated. */
static __inline__ unsigned int PtrVecRef_size(PtrVecRef *l)
{
    return l->v ? (unsigned int)(l->v->end - l->v->begin) : 0;
}

/* Entries the storage holds; 0 before it is allocated. The locals are load-bearing: the
 * ternary spelling of PtrVecRef_size changes the code of all four callers. */
static __inline__ unsigned int PtrVecRef_capacity(PtrVecRef *l)
{
    PtrVec *v = l->v;
    if (v) {
        void **b = v->begin;
        void **c = v->cap;
        return c - b;
    }
    return 0;
}

/* Nonzero while another entry fits without growing the storage. */
static __inline__ int PtrVecRef_hasRoom(PtrVecRef *l)
{
    return PtrVecRef_size(l) < PtrVecRef_capacity(l);
}

extern PtrVecRef D_00754C30;            /* every registered object */
extern PtrVecRef D_00754C50;            /* objects func_0031D3D0 adds (0x31D614) */
extern PtrVecRef D_00754C58;            /* every other object */

/* The first entry of [first, last) that equals *val, or last. tag is the iterator category
 * of STL's __find, called by the inlined find: not read; retail's callers pass 0 (0x30F924,
 * 0x30F960). */
void **func_00312DB8(void **first, void **last, void **val, void *tag);

/* One pass over the list of every object (D_00754C30): release those not yet released, and
 * age, then delete and drop, the released ones. */
void func_0030F8B0(void);
/* Each frame: age, delete and drop the released objects; call the others (0030f650.c). */
void ObjTrans(void);

#endif /* GODHAND_PTRVEC_H */
