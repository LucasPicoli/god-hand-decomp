/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/globals.h"
#include "godhand/cOmBase.h"
#include "godhand/cOl1c.h"
#include "godhand/cOm57.h"


/* sn-2.95.3-136 */





__attribute__((section(".text.func_0017B940")))
int func_0017B940(char *p)
{
    unsigned char frame[0x10] __attribute__((aligned(16)));
    int i, j;
    int idx, b, obj;
    int lo, q, r, n;
    unsigned char ok;
    int tbl;

    func_001B6FB8((cOmBase *)p);
    /* the casts: p is the object as bytes, 0xF0 holds its position pointer, 0x100 is a vector */
    func_0017C028((cOl1c *)p, *(cVec **)(p + 0xF0), (cVec *)(p + 0x100));
    tbl = (int)D_00421AD0;
    lo = 0;
    i = 0;
    while (i < 3) {
        j = 1;
        n = i + 1;
        q = i / 2;
        r = i - q * 2;
        for (; j < 5; j++) {
            if (r == 0) {
                idx = *(unsigned char *)(q + tbl) + j - 1;
                ok = ((*(int *)frame = b = *(unsigned char *)(p + 0x2B4)), (idx >= lo && idx < b));
                if (ok) obj = *(int *)(*(int *)(p + 0x278) + idx * 4); else obj = 0;
                *(int *)(obj + 0x154) |= CPARTS_NO_LOCAL | CPARTS_NO_PARENT;
            }
        }
        i = n;
    }
    return 1;
}

/* sn-2.95.3-136 */





__attribute__((section(".text.func_001A8980")))
int func_001A8980(char *p)
{
    unsigned char frame[0x10] __attribute__((aligned(16)));
    int i, j;
    int idx, b, obj;
    int lo, q, r, n;
    unsigned char ok;
    int tbl;

    func_001B6FB8((cOmBase *)p);
    /* the casts: p is the object as bytes, 0xF0 holds its position pointer, 0x100 is a vector */
    func_001A9210((cOm57 *)p, *(cVec **)(p + 0xF0), (cVec *)(p + 0x100));
    tbl = (int)D_00427948;
    lo = 0;
    i = 0;
    while (i < 3) {
        j = 1;
        n = i + 1;
        q = i / 2;
        r = i - q * 2;
        for (; j < 5; j++) {
            if (r == 0) {
                idx = *(unsigned char *)(q + tbl) + j - 1;
                ok = ((*(int *)frame = b = *(unsigned char *)(p + 0x2B4)), (idx >= lo && idx < b));
                if (ok) obj = *(int *)(*(int *)(p + 0x278) + idx * 4); else obj = 0;
                *(int *)(obj + 0x154) |= CPARTS_NO_LOCAL | CPARTS_NO_PARENT;
            }
        }
        i = n;
    }
    *(int *)(p + 0x5A0) |= 0x10;
    return 1;
}
