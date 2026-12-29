/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibMalloc.h"
#include "godhand/criStm.h"
#include "godhand/StdString.h"
#include "godhand/stlAlloc.h"

extern void __assert(const char *, int, const char *);
extern void func_003A51F4(char *, const char *, size_t);      /* memmove */

__attribute__((section(".text.func_003BB178")))
StdString *func_003BB178(StdString *self, unsigned int pos, unsigned int n1, const char *s,
                         unsigned int n2)
{
    size_t len;
    size_t newlen;
    size_t sz;
    StdStringRep *rp;
    int need;

    len = STDSTRING_REP(self)->len;
    if (pos > len)
        __assert(D_0045C3F8, 156, D_0045C430);
    if (n1 > len - pos)
        n1 = len - pos;
    if (len - n1 > 0xFFFFFFFEU - n2)
        __assert(D_0045C3F8, 159, D_0045C440);
    newlen = len - n1 + n2;

    sz = newlen + 1;
    STDSTRING_REP(self)->selfish = 0;
    rp = STDSTRING_REP(self);
    need = (rp->ref > 1 || sz > rp->res || 2 * (sz <= 16 ? 16 : sz) < rp->res);

    if (need) {
        size_t ss;
        size_t i;
        size_t nb;
        size_t cpos;
        size_t cend;
        StdStringRep *p;
        char *d;
        const char *src;
        size_t cn;
        char *odat;
        StdStringRep *orep;

        ss = newlen + 1;
        i = 16;
        while (i < ss)
            i *= 2;
        cend = pos + n1;
        cpos = pos + n2;
        nb = i + 16;
        if (nb > 128) {
            void *r = func_003A7C70(nb);
            if (r == 0)
                r = func_0031D6E8(nb);
            p = (StdStringRep *)r;
        } else {
            size_t idx;
            void **fl;
            void *q;
            idx = (nb + 7) / 8;
            idx = idx - 1;
            fl = D_003C4030 + idx;
            q = *fl;
            if (q == 0) {
                p = (StdStringRep *)func_0031D928((nb + 7) & ~7);
            } else {
                *fl = ((StlObj *)q)->free_list_link;
                p = (StdStringRep *)q;
            }
        }
        p->res = i;
        p->ref = 1;
        p->selfish = 0;
        d = (char *)(p + 1);

        src = self->dat;
        if (pos)
            func_003A5148(d, src, pos);

        src = self->dat + pos;
        src += n1;
        cn = len - cend;
        if (cn)
            func_003A5148(d + cpos, src, cn);

        src = s;
        if (n2)
            func_003A5148(d + pos, src, n2);

        odat = self->dat;
        orep = (StdStringRep *)odat - 1;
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
                ((StlObj *)orep)->free_list_link = *dfl;
                *dfl = orep;
            }
        }
        self->dat = d;
    } else {
        size_t mpos;
        const char *msrc;
        size_t mn;
        char *mdat;

        mdat = self->dat;
        mpos = pos + n2;
        msrc = mdat + pos;
        msrc += n1;
        mn = len - (pos + n1);
        if (mn)
            func_003A51F4(mdat + mpos, msrc, mn);
        mdat = self->dat;
        if (n2)
            func_003A5148(mdat + pos, s, n2);
    }
    STDSTRING_REP(self)->len = newlen;
    return self;
}
