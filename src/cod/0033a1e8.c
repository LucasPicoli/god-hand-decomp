/* cygnus-2.96 matched TU. */
#include "godhand/criSj.h"
#include "godhand/globals.h"

#define SJUNI_POOL_NUM  0x40

extern SjUni D_003E7FF0[SJUNI_POOL_NUM];
extern int Forward340AE8_33A028(void);

/* Takes a free object from the pool, sets it up on buf (size bytes) and resets it; 0 when none is
 * free (0x33A248). */
__attribute__((section(".text.sjuni_Create")))
SjUni *sjuni_Create(int mode, SjUniChunk *buf, int size)
{
    int i;
    SjUni *e;
    for (i = 0; i < SJUNI_POOL_NUM; i++) if (D_003E7FF0[i].used == 0) break;
    if (i == SJUNI_POOL_NUM) return 0;
    e = &D_003E7FF0[i];
    e->used = 1;
    e->vtbl = D_003E7FB8;
    e->mode = mode;
    e->uuid = D_00455BA8;
    e->buf = buf;
    e->nchunk = size / 16;    /* 16 bytes, the size of an SjUniChunk (criSj.h:55) */
    /* the default callback takes no arguments (000000.c:2085) */
    e->err = (void (*)(void *, int))Forward340AE8_33A028;
    e->errObj = e;
    sjuni_Reset(e);
    return e;
}
