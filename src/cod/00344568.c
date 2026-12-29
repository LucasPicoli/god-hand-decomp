/* cygnus-2.96: func_00344568, allocates a buffer for a creator handle (own pool or user malloc) and records it. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void *mwsfcre_OrgMalloc(MwsfdHn *hn, unsigned int size);
extern void *mwsfcre_UsrMalloc(int size);
extern int mwsfcre_IncMallocCnt(void *a0);

__attribute__((section(".text.func_00344568")))
void *func_00344568(MwsfdHn *hn, int size)
{
    /* a pointer: reading hn->pool.on directly comes out 2 instructions short */
    MwsfdPool *pool = &hn->pool;
    void *p;

    if (hn->nbuf >= MWSFD_BUF_NUM) {
        MWSFSVM_Error(D_00457748);
        return 0;
    }
    if (size < 0)
        return 0;
    if (pool->on != 0)
        p = mwsfcre_OrgMalloc(hn, size);
    else
        p = mwsfcre_UsrMalloc(size);
    if (p != 0) {
        hn->buf[hn->nbuf] = p;
        mwsfcre_IncMallocCnt(hn);
    }
    return p;
}
