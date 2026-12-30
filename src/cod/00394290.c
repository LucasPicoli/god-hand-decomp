/* sn-2.95.3-136 matched TU. */
#include "godhand/regTbl.h"
#include "godhand/newlibStdlib.h"
#include "godhand/newlibStdio.h"

extern int func_003A6CD8();

__attribute__((section(".text.patch_sym_uses")))
int patch_sym_uses(RegReloc *e, int count, int key, int base) {
    unsigned int i; unsigned int f4;
    i = count - 1;
    if (count != 0) {
        do {
            f4 = e->info;
            if ((f4 >> 8) == (unsigned)key) {
                /* (unsigned char *): the record holds the address as an int */
                if (patch((unsigned char *)e->where, f4 & 0xFF, base + e->addend) == 0) return 0;
            }
            e++; i--;
        } while (i != 0xFFFFFFFFu);
    }
    return 1;
}

#define va_start(ap, last) (ap = (void *)((char *)__builtin_next_arg(last) - 0x30))
#define va_end(ap)

__attribute__((section(".text.sscanf")))
int sscanf(const char *str, const char *fmt, ...) {
    int ret;
    va_list ap;
    FILE f;
    f._flags = 4;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._r = strlen(str);
    f._read = (void *)func_003A6CD8;
    f._ub._base = 0;
    f._lb._base = 0;
    f._data = D_003FA62C;
    va_start(ap, fmt);
    ret = __svfscanf(&f, fmt, ap);
    va_end(ap);
    return ret;
}

__attribute__((section(".text.define_symbol_weak")))
int define_symbol_weak(RegEnt *a0) {
    RegTbl *node;
    RegEnt *elem;
    int cnt;
    node = D_003F852C;
    if (node != 0) {
        do {
            cnt = node->count;
            elem = node->ents;
            if (cnt != 0) {
                do {
                    if (elem->active != 0 && elem->id == a0->id &&
                        func_003A5678(elem->name, a0->name) == 0) {
                        return 1;
                    }
                    elem++;
                } while (--cnt != 0);
            }
            node = node->next;
        } while (node != 0);
    }
    return define_symbol(a0);
}
