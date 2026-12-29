/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibMalloc.h"
#include "godhand/StdString.h"

extern void InitObjectFull_3806D8(void *);

/* sn-2.95.3-136 matched TU. */



typedef struct Pair {
    char *dat;
    int x;
} Pair;

typedef struct Vec {
    StdString *start;
    StdString *finish;
    StdString *eos;
} Vec;

typedef struct PVec {
    Pair *start;
    Pair *finish;
    Pair *eos;
} PVec;

typedef struct Sub {
    StdString m0;
    StdString m4;
    Vec v8;
    PVec v14;
} Sub;


extern void __builtin_delete(void *);              /* operator delete */


__attribute__((section(".text.func_0037DC88")))
void func_0037DC88(char *self, int in_chrg)
{
    Sub *p;

    InitObjectFull_3806D8(self);
    p = *(Sub **)(self + 0x10);
    if (p != 0) {
        PVec *pv = &p->v14;
        Vec *sv = &p->v8;
        Pair *q;
        Pair *qe;
        StdString *r;
        StdString *re;

        /* destroy(v14.begin(), v14.end()) */
        q = p->v14.start;
        qe = pv->finish;
        while (q < qe) {
            char *odat = q->dat;
            StdStringRep *orep = (StdStringRep *)(odat - 16);
            if (--orep->ref == 0) {
                size_t dn = orep->res + 16;
                if (dn > 128) {
                    free(orep);
                } else {
                    size_t di;
                    void **dfl;
                    di = (dn + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)(odat - 16) = (char *)*dfl;
                    *dfl = orep;
                }
            }
            q = q + 1;
        }

        /* v14.deallocate() */
        {
            Pair *en = pv->eos;
            Pair *st = pv->start;
            int cap = en - st;
            if (cap != 0) {
                size_t db = cap * 8;
                if (db > 128) {
                    free(st);
                } else {
                    size_t di;
                    void **dfl;
                    di = (db + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)st = (char *)*dfl;
                    *dfl = st;
                }
            }
        }

        /* destroy(v8.begin(), v8.end()) */
        re = sv->finish;
        r = p->v8.start;
        while (r < re) {
            char *odat = r->dat;
            StdStringRep *orep = (StdStringRep *)(odat - 16);
            if (--orep->ref == 0) {
                size_t dn = orep->res + 16;
                if (dn > 128) {
                    free(orep);
                } else {
                    size_t di;
                    void **dfl;
                    di = (dn + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)(odat - 16) = (char *)*dfl;
                    *dfl = orep;
                }
            }
            r = r + 1;
        }

        /* v8.deallocate() */
        {
            StdString *en = sv->eos;
            StdString *st = sv->start;
            int cap = en - st;
            if (cap != 0) {
                size_t db = cap * 4;
                if (db > 128) {
                    free(st);
                } else {
                    size_t di;
                    void **dfl;
                    di = (db + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)st = (char *)*dfl;
                    *dfl = st;
                }
            }
        }

        /* ~m4 */
        {
            char *odat = p->m4.dat;
            StdStringRep *orep = (StdStringRep *)(odat - 16);
            if (--orep->ref == 0) {
                size_t dn = orep->res + 16;
                if (dn > 128) {
                    free(orep);
                } else {
                    size_t di;
                    void **dfl;
                    di = (dn + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)(odat - 16) = (char *)*dfl;
                    *dfl = orep;
                }
            }
        }

        /* ~m0 */
        {
            char *odat = p->m0.dat;
            StdStringRep *orep = (StdStringRep *)(odat - 16);
            if (--orep->ref == 0) {
                size_t dn = orep->res + 16;
                if (dn > 128) {
                    free(orep);
                } else {
                    size_t di;
                    void **dfl;
                    di = (dn + 7) / 8;
                    di = di - 1;
                    dfl = D_003C4030 + di;
                    *(char **)(odat - 16) = (char *)*dfl;
                    *dfl = orep;
                }
            }
        }

        __builtin_delete(p);
    }

    /* ~m44 */
    {
        char *odat = *(char **)(self + 0x44);
        StdStringRep *orep = (StdStringRep *)(odat - 16);
        if (--orep->ref == 0) {
            size_t dn = orep->res + 16;
            if (dn > 128) {
                free(orep);
            } else {
                size_t di;
                void **dfl;
                di = (dn + 7) / 8;
                di = di - 1;
                dfl = D_003C4030 + di;
                *(char **)(odat - 16) = (char *)*dfl;
                *dfl = orep;
            }
        }
    }

    /* ~m40 */
    {
        char *odat = *(char **)(self + 0x40);
        StdStringRep *orep = (StdStringRep *)(odat - 16);
        if (--orep->ref == 0) {
            size_t dn = orep->res + 16;
            if (dn > 128) {
                free(orep);
            } else {
                size_t di;
                void **dfl;
                di = (dn + 7) / 8;
                di = di - 1;
                dfl = D_003C4030 + di;
                *(char **)(odat - 16) = (char *)*dfl;
                *dfl = orep;
            }
        }
    }

    /* ~m3C */
    {
        char *odat = *(char **)(self + 0x3C);
        StdStringRep *orep = (StdStringRep *)(odat - 16);
        if (--orep->ref == 0) {
            size_t dn = orep->res + 16;
            if (dn > 128) {
                free(orep);
            } else {
                size_t di;
                void **dfl;
                di = (dn + 7) / 8;
                di = di - 1;
                dfl = D_003C4030 + di;
                *(char **)(odat - 16) = (char *)*dfl;
                *dfl = orep;
            }
        }
    }

    /* ~m14[10], in reverse */
    {
        StdString *b = (StdString *)(self + 0x14);
        StdString *e = (StdString *)(self + 0x3C);
        if (b != 0) {
            if (b != e) {
                do {
                    char *odat;
                    StdStringRep *orep;
                    e = e - 1;
                    odat = e->dat;
                    orep = (StdStringRep *)(odat - 16);
                    if (--orep->ref == 0) {
                        size_t dn = orep->res + 16;
                        if (dn > 128) {
                            free(orep);
                        } else {
                            size_t di;
                            void **dfl;
                            di = (dn + 7) / 8;
                            di = di - 1;
                            dfl = D_003C4030 + di;
                            *(char **)(odat - 16) = (char *)*dfl;
                            *dfl = orep;
                        }
                    }
                } while (b != e);
            }
        }
    }

    if (in_chrg & 1) {
        __builtin_delete(self);
    }
}
