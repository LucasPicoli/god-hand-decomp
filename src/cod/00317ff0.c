/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjPtrArrayWrapper.h"
#include "godhand/heapArena.h"

/* memmove. No header declares it: main has 32 local declarations of it, 31 with these
 * types (git grep -h "extern.*func_003A51F4(" -- src). */
extern void *func_003A51F4(void *dst, const void *src, unsigned int n);

/* Inlined g++ 2.x __copy_trivial: copy [first, last) to result and return the
 * end pointer. It works in bytes, as __copy_trivial's memmove length is: in
 * elements (last - first, dst + n), 3 words differ. Inlined by hand at the
 * second call, 5 words differ. */
static __inline__ void **copy_tail(void **first, void **last, void **result)
{
    int bytes = (char *)last - (char *)first;  /* in bytes, as above */
    void **dst = result;

    result = (void **)((char *)dst + bytes);   /* in bytes, as above */
    func_003A51F4(dst, first, (bytes >> 2) * sizeof(void *));
    return result;
}

/* Inlined g++ 2.x __copy_backward_t: shift [first, last) right so it ends at
 * result. */
static __inline__ void copy_backward(void **first, void **last, void **result)
{
    int n = last - first;

    func_003A51F4(result - n, first, n * sizeof(void *));
}

/* g++ 2.x vector<void *>::insert_aux: insert *val before pos, growing capacity
 * (doubling, or 1 when empty) if full. The null checks before placement writes
 * are g++ 2.95's inlined placement-new null checks. */
__attribute__((section(".text.PtrVec_insertAux")))
void PtrVec_insertAux(PtrVec *vec, void **pos, void **val)
{
    if (vec->end != vec->cap) {
        void *x_copy;
        void **old_end;

        if (vec->end != 0) {
            *vec->end = *(vec->end - 1);
        }
        old_end = vec->end;
        vec->end = old_end + 1;
        x_copy = *val;
        copy_backward(pos, old_end - 1, old_end);
        *pos = x_copy;
    } else {
        unsigned int old_size = vec->end - vec->begin;
        unsigned int len = old_size != 0 ? old_size * 2 : 1;
        void **new_start = _MemoryAlloc(len * sizeof(void *), PTRVEC_ALIGN, D_003C3CF0);
        void **new_finish;
        void **old;
        int bytes;

        /* The same byte arithmetic, inlined: in elements, 83 for 82 instructions. */
        bytes = (char *)pos - (char *)vec->begin;
        new_finish = (void **)((char *)new_start + bytes); /* in bytes, as above */
        func_003A51F4(new_start, vec->begin, (bytes >> 2) * sizeof(void *));
        if (new_finish != 0) {
            *new_finish = *val;
        }
        new_finish++;
        new_finish = copy_tail(pos, vec->end, new_finish);

        old = vec->begin;
        if (old != 0) {
            cHeap_free(cHeap_ownerOf(old), old);
        }
        vec->begin = new_start;
        vec->end = new_finish;
        vec->cap = new_start + len;
    }
}
