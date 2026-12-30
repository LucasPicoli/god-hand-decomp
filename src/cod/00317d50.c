/* sn-2.95.3-136 matched TU. */

/* This file calls the constructor, whose name the typedef would take. */
#define COBJBASE_NO_TYPEDEF
#include "godhand/vu0.h"
#include "godhand/cObj30E0.h"
#include "godhand/heapArena.h"
#include "godhand/newlibString.h"
#include "godhand/cObj21C0.h"
#include "godhand/cObjBase.h"

/* sn-2.95.3-136 with -fno-gcse (gcse hoists obj + 0x3000 above the first
 * loop and shares one -1 between the loops; retail does neither). Cloned
 * from ObjFactory_create101. */





extern char D_0044B528[];               /* method table of this class */


#define COBJ30E0_NO_NEW     0x10000     /* D_00747A34 bit: this allocator is locked */
/* Vectors stored through the object base with the offset in the
 * instruction, as retail does. */
#define OFS(f)              ((int)&((cObj30E0 *)0)->f)

/* Allocates and zeroes a 0x30E0-byte object, runs the cObjBase constructor,
 * sets its method table, zeroes the vectors of its 44 records, its grid and
 * its loose vectors, and clears its flags. 0 when the allocator is locked or
 * full. */
__attribute__((section(".text.ObjFactory_create600")))
void *ObjFactory_create600(void)
{
    cObj30E0 *obj;
    cObj30E0 *self;
    cObj30E0Ent *e;
    cObj30E0Vec *row;
    cObj30E0Vec *v;
    int i;
    int n;
    int next;

    if (D_00747A34 & COBJ30E0_NO_NEW)
        goto none;
    obj = _MemoryAlloc(COBJ30E0_SIZE, COBJ30E0_ALIGN, &D_00754C10);
    if (obj == 0)
        goto none;
    func_003A52F0(obj, 0, COBJ30E0_SIZE);
    self = obj;
    /* (struct cObjBase *): cObj30E0 derives from cObjBase */
    cObjBase((struct cObjBase *)self);
    self->vt = D_0044B528;
    e = self->ent;
    n = COBJ30E0_ENT_NUM - 1;
    do {
        VU0_SQC2_VF0(e, 0x00);
        VU0_SQC2_VF0(e, 0x10);
        VU0_SQC2_VF0(e, 0x30);
        VU0_SQC2_VF0(e, 0x40);
        VU0_SQC2_VF0(e, 0x50);
        VU0_SQC2_VF0(e, 0x80);
        e++;
    } while (--n != -1);
    VU0_SQC2_VF0(obj, OFS(vec2F80));
    VU0_SQC2_VF0(obj, OFS(vec2FB0));
    VU0_SQC2_VF0(obj, OFS(vec2FD0));
    VU0_SQC2_VF0(obj, OFS(vec2FE0));
    v = obj->grid[0];
    i = COBJ30E0_GRID_ROWS - 1;
    /* One counter for both levels: retail keeps the row count and the column
     * count in the same register and the next row count in another. */
    do {
        next = i - 1;
        row = v + COBJ30E0_GRID_COLS;
        i = COBJ30E0_GRID_COLS - 1;
        do {
            VU0_SQC2_VF0(v, 0x00);
            v++;
        } while (--i != -1);
        i = next;
        v = row;
    } while (i != -1);
    VU0_SQC2_VF0(obj, OFS(vec30C0));
    VU0_SQC2_VF0(obj, OFS(vec30D0));
    obj->flag4D0 = 0;
    obj->flag1390 = 0;
    obj->flag2FA0 = 0;
    obj->flag4E0 = 0;
    obj->flag2FF0 = 0;
    obj->count30A4 = 0;
    return obj;
none:
    /* Dead store: keeps self and obj in two registers, as in create101. */
    self = 0;
    return 0;
}

/* sn-2.95.3-136 with -fno-gcse (gcse hoists obj + 0x3000 above the first
 * loop and shares one -1 between the loops; retail does neither). Cloned
 * from ObjFactory_create101. */





extern char D_0044B528[];               /* method table of this class */


#define COBJ30E0_NO_NEW     0x100000    /* D_00747A34 bit: this allocator is locked */
/* Vectors stored through the object base with the offset in the
 * instruction, as retail does. */
#define OFS(f)              ((int)&((cObj30E0 *)0)->f)

/* Allocates and zeroes a 0x30E0-byte object, runs the cObjBase constructor,
 * sets its method table, zeroes the vectors of its 44 records, its grid and
 * its loose vectors, and clears its flags. 0 when the allocator is locked or
 * full. */
__attribute__((section(".text.ObjFactory_create30E0Default")))
void *ObjFactory_create30E0Default(void)
{
    cObj30E0 *obj;
    cObj30E0 *self;
    cObj30E0Ent *e;
    cObj30E0Vec *row;
    cObj30E0Vec *v;
    int i;
    int n;
    int next;

    if (D_00747A34 & COBJ30E0_NO_NEW)
        goto none;
    obj = _MemoryAlloc(COBJ30E0_SIZE, COBJ30E0_ALIGN, &D_00754220);
    if (obj == 0)
        goto none;
    func_003A52F0(obj, 0, COBJ30E0_SIZE);
    self = obj;
    /* (struct cObjBase *): cObj30E0 derives from cObjBase */
    cObjBase((struct cObjBase *)self);
    self->vt = D_0044B528;
    e = self->ent;
    n = COBJ30E0_ENT_NUM - 1;
    do {
        VU0_SQC2_VF0(e, 0x00);
        VU0_SQC2_VF0(e, 0x10);
        VU0_SQC2_VF0(e, 0x30);
        VU0_SQC2_VF0(e, 0x40);
        VU0_SQC2_VF0(e, 0x50);
        VU0_SQC2_VF0(e, 0x80);
        e++;
    } while (--n != -1);
    VU0_SQC2_VF0(obj, OFS(vec2F80));
    VU0_SQC2_VF0(obj, OFS(vec2FB0));
    VU0_SQC2_VF0(obj, OFS(vec2FD0));
    VU0_SQC2_VF0(obj, OFS(vec2FE0));
    v = obj->grid[0];
    i = COBJ30E0_GRID_ROWS - 1;
    /* One counter for both levels: retail keeps the row count and the column
     * count in the same register and the next row count in another. */
    do {
        next = i - 1;
        row = v + COBJ30E0_GRID_COLS;
        i = COBJ30E0_GRID_COLS - 1;
        do {
            VU0_SQC2_VF0(v, 0x00);
            v++;
        } while (--i != -1);
        i = next;
        v = row;
    } while (i != -1);
    VU0_SQC2_VF0(obj, OFS(vec30C0));
    VU0_SQC2_VF0(obj, OFS(vec30D0));
    obj->flag4D0 = 0;
    obj->flag1390 = 0;
    obj->flag2FA0 = 0;
    obj->flag4E0 = 0;
    obj->flag2FF0 = 0;
    obj->count30A4 = 0;
    return obj;
none:
    /* Dead store: keeps self and obj in two registers, as in create101. */
    self = 0;
    return 0;
}
