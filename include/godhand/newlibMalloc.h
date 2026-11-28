/* include/godhand/newlibMalloc.h - newlib mallocr.c chunk types and the bin array (sn code at 0x3AC090..).
 *
 * Names are newlib's; offsets are exact.
 */
#ifndef GODHAND_NEWLIBMALLOC_H
#define GODHAND_NEWLIBMALLOC_H

#include "godhand/newlibStddef.h"

typedef unsigned int INTERNAL_SIZE_T;

struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};

typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;

extern mbinptr D_003FA9D0[];      /* __malloc_av_ */

/* malloc and free, and the reentrant calls under them; each takes the lock on the reent. */
void *func_003A7C70(unsigned int n);                /* malloc */
void UpdateGlobalPtrWithParam_3A7CC0(void *p);      /* free */
void *func_003AC2F8(void *RARG, size_t bytes);       /* _malloc_r */
void func_003ACA28(void *RARG, void *mem);          /* _free_r */
void __malloc_lock(void *r);
void __malloc_unlock(void *r);

#endif /* GODHAND_NEWLIBMALLOC_H */
