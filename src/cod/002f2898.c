/* sn-2.95.3-136: func_002F2898, enemy action setup from its parameter block: copies counts, range and offsets, resolves the start position. */
#include "godhand/cNode.h"
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/globals.h"
typedef struct {
    char pad0[0x13C];
    float range;          /* 0x13C */
    char pad140[0x8];
    cObjSimpleVec3 ofs;        /* 0x148 */
    char pad154[0x18];
    int kind;             /* 0x16C */
    int arg;              /* 0x170 */
    char pad174[0x18];
    unsigned char count;  /* 0x18C */
    signed char track;    /* 0x18D */
} EmActPrm;

typedef struct {
    cNode base;           /* 0x000 */
    char padF4[0xF];
    signed char node;     /* 0x103 */
    char pad104[0xC];
    EmActPrm *prm;       /* 0x110 */
    char pad114[0x10C];
    char work[0x90];      /* 0x220 */
    int kind;             /* 0x2B0 */
    int arg;              /* 0x2B4 */
    int count;            /* 0x2B8 */
    char pad2BC[0x4];
    cVec pos;             /* 0x2C0 */
    unsigned char track;  /* 0x2D0 */
    char pad2D1[0x3];
    int handle;           /* 0x2D4 */
    float range;          /* 0x2D8 */
    char pad2DC[0x4];
    cVec ofs;        /* 0x2E0 */
} EmAct;

extern void func_002D9F68(EmAct *a, char *msg, int v);
extern void *StoreVecFromFieldB0_2B6160(cVec *out, EmAct *a);
extern int func_0031D098(void *work);

static inline void setVec4(cVec *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = 1.0f;
}

__attribute__((section(".text.func_002F2898")))
int func_002F2898(EmAct *a)
{
    EmActPrm *p = a->prm;
    cVec v;
    int kind;

    a->range = p->range;
    a->kind = p->kind;
    a->arg = p->arg;
    if (a->kind >= 3) {
        func_002D9F68(a, D_0044EED0, a->kind);
        return 0;
    }
    if (a->kind == 0)
        a->count = p->count + 1;
    else
        a->count = p->count;

    a->track = a->prm->track != 0;
    setVec4(&a->ofs, a->prm->ofs.x, a->prm->ofs.y, a->prm->ofs.z);

    if (a->node == -1)
        func_002B6310(&v, &a->base);
    else
        StoreVecFromFieldB0_2B6160(&v, a);
    cVec_copy3(&a->pos, &v);

    if (a->track)
        a->handle = func_0031D098(a->work);

    kind = a->kind;
    if (kind == 1 && a->count == 0) {
        func_002D9F68(a, D_0044EEE8, 0);
        a->count = kind;
    }
    return 1;
}
