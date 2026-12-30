/* cygnus-2.96 matched TU. */
#include "godhand/eeRegs.h"

#include "godhand/sftim.h"

typedef struct {
    /* 0x00 */ long long tag;
    /* 0x08 */ long long tag2;
    /* 0x10 */ int f10;
    /* 0x14 */ int f14;
} ViEnt;

extern void scTag2(void *p, unsigned int a, unsigned int b, unsigned int c);
extern void func_00355880(unsigned int chcr);   /* setD4_CHCR */

__attribute__((section(".text.viBufReset")))
int viBufReset(ViBuf *b)
{
    ViEnt *e;
    int i;
    unsigned int madr;
    unsigned int tadr;
    volatile unsigned int *qwc;

    b->active = 1;
    b->rd = 0;
    b->rdofs = 0;
    b->wr = 0;
    b->f58 = 0;
    b->f5C = 0;
    i = 0;
    if (b->nent > 0) {
        e = (ViEnt *) b->ent;
        do {
            e->f10 = 0;
            e->f14 = 0;
            e->tag = -1;
            e->tag2 = -1;
            i++;
            e++;
        } while (i < b->nent);
    }
    /* (int): the DMA tags and MADR take the address as a number */
    for (i = 0; i < b->nblk; i++) {
        scTag2((char *) b->tagp + i * 16,
               ((i << 11) + (int)b->base) & 0x0FFFFFFF, 3, 0x80);
    }
    scTag2((char *) b->tagp + i * 16, (unsigned int)b->tagp & 0x0FFFFFFF, 2, 0);
    qwc = &D4_QWC;
    madr = (int)b->base & 0x0FFFFFFF;
    tadr = (unsigned int)b->tagp & 0x0FFFFFFF;
    *qwc = 0;
    D4_MADR = madr;
    D4_TADR = tadr;
    func_00355880(5);
    return 1;
}
