/* sn-2.95.3-136 matched TU. */
#include "godhand/iopModStop.h"

/* A 32-bit word stored unaligned, low byte first. */
#define REL_WORD(p)  ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)

/* Relocate a loaded table by base: move its pointers, resolve its entries,
 * apply the packed local relocations and the symbol relocations, add base to
 * each nonzero word of ptrs, then link it at the end of the table list. Returns 0, or the step that failed. */
__attribute__((section(".text.relocate_dll")))
int relocate_dll(RegTbl *tbl, int base)
{
    RegEnt *ent;
    RegReloc *rel;
    unsigned char *rp;
    unsigned char *where;
    unsigned char *lo;
    unsigned char *p;
    int off;
    int type;
    int loType;
    int hi;
    int *ptr;
    int addr;
    int loAddr;
    int n;
    RegTbl *t;

    if (tbl->handleA != 0)
        tbl->handleA = (RegReloc *)((char *)tbl->handleA + base);
    if (tbl->ents != 0)
        tbl->ents = (RegEnt *)((char *)tbl->ents + base);
    if (tbl->unk14 != 0)
        tbl->unk14 += base;
    if (tbl->start != 0)
        /* (void (*)(void)), (char *): base is in bytes */
        tbl->start = (void (*)(void))((char *)tbl->start + base);
    if (tbl->fini != 0)
        tbl->fini = (void (*)(void))((char *)tbl->fini + base);
    if (tbl->ptrs != 0)
        tbl->ptrs = (int *)((char *)tbl->ptrs + base);
    if (tbl->relStream != 0)
        tbl->relStream += base;
    if (tbl->unk38 != 0)
        tbl->unk38 += base;
    tbl->next = 0;

    n = tbl->count;
    ent = tbl->ents;
    while (n != 0) {
        ent->name += base;
        ent->active = 0;
        switch (ent->kind) {
        default:
            return 7;
        case 0:
            ent->value += base;
            break;
        case 2:
            ent->value += base;
            if (define_symbol_global(ent) == 0)
                return 8;
            break;
        case 1:
            ent->value = lookup_symbol(ent->name, ent->id);
            break;
        case 3:
            ent->value += base;
            define_symbol_weak(ent);
            break;
        case 4:
            if (define_symbol_global(ent) == 0)
                return 9;
            break;
        }
        ent++;
        n--;
    }

    if (tbl->relStream != 0) {
        rp = tbl->relStream;
        where = 0;
        for (;;) {
            type = *rp & 3;
            off = *rp & ~3;
            rp++;
            if (off == 0) {
                addr = REL_WORD(rp);
                rp += 4;
                if (addr == 0)
                    break;
                where = (unsigned char *)(addr + base);
            } else {
                where += off;
            }
            switch (type) {
            case 0:
                patch(where, 6, base + *(unsigned short *)where);
                break;
            case 1:
                hi = *(unsigned short *)where << 16;
                p = rp;
                lo = where;
                for (;;) {
                    loType = *p & 3;
                    off = *p & ~3;
                    p++;
                    if (off == 0) {
                        loAddr = REL_WORD(p);
                        p += 4;
                        if (loAddr == 0)
                            return 10;
                        lo = (unsigned char *)(loAddr + base);
                    } else {
                        lo += off;
                    }
                    if (loType == 0) {
                        hi += *(short *)lo;
                        break;
                    }
                }
                patch(where, 5, base + hi);
                break;
            case 2:
                patch(where, 4, base + ((*(unsigned int *)where & 0x3FFFFFF) << 2));
                break;
            case 3:
                patch(where, 2, base + *(unsigned int *)where);
                break;
            }
        }
    }

    n = tbl->handleB;
    rel = tbl->handleA;
    while (n != 0) {
        rel->where = base + rel->where;
        if (patch((unsigned char *)rel->where, rel->info & 0xFF, tbl->ents[rel->info >> 8].value + rel->addend) == 0)
            return 10;
        n--;
        rel++;
    }

    n = tbl->ptrCount;
    ptr = tbl->ptrs;
    while (n != 0) {
        if (*ptr != 0)
            *ptr += base;
        n--;
        ptr++;
    }

    for (t = D_003F852C; t->next != 0; t = t->next)
        ;
    t->next = tbl;
    snDllCacheFlush();
    return 0;
}
