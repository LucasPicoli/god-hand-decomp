/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/motion.h"
#include "godhand/globals.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cEm00.h"
#include "godhand/cObjBaseFn.h"

extern void *SearchData(void *a, void *b, int c);
extern void *D_00747A4C;
extern unsigned char D_007474A0[];
extern void cMessDrawFont_setBodyData(void *a0, void *a1, void *a2, void *a3);
extern void cMessDrawFont_setRubyData(void *a0, int a1, int a2);
extern void cMessDrawFont_setDrawCounter(void *a0, int a1, int a2);
extern void cMessDrawFont_setDrawPos(void *a0, int a1, float x, float y);
extern void func_002AF668(void *a0, float x, float y);
extern void func_002AF678(void *a0, float x, float y);
extern void func_002AF688(void *a0, float x, float y);
extern void func_002AF698(void *a0, float x, float y);
extern void func_002AF6A8(void *a0, int a1, int a2);
extern void func_002AF6B8(void *a0, int a1);
extern void func_002AF708(void *a0, int a1);
extern void func_002AF710(void *a0, int a1, unsigned int a2);
extern void func_002AF720(void *a0, float x);
extern void cEmManage_EntryEm(void *, void *, int, void *);
extern int irand(void);
extern unsigned char D_005864F0[];
extern int moveMotion(void *a0);
extern float fRand1_1(void);

/* SN ProDG ee-gcc 2.95.3 matched TU. */








/* A table's address, from its offset in the file. */
#define SCROLL_TABLE(self, field) \
    ((__typeof__((self)->data->field))((char *)(self)->data + (int)(self)->data->field))

__attribute__((section(".text.func_0012E670")))
void func_0012E670(cCollisionScroll *self)
{
    void *t;
    ScrollData *h;

    if (self->data != 0) {
        return;
    }
    t = SearchData(D_00747A4C, D_0041D418, 0);
    if (t == 0) {
        return;
    }
    h = SearchData(t, D_0041D420, 0);
    self->data = h;
    if (h == 0) {
        return;
    }
    self->data->layers = SCROLL_TABLE(self, layers);
    self->data->groups = SCROLL_TABLE(self, groups);
    self->data->unk08 = SCROLL_TABLE(self, unk08);
    self->data->unk0C = SCROLL_TABLE(self, unk0C);
    self->data->entries = SCROLL_TABLE(self, entries);
    self->data->cells = SCROLL_TABLE(self, cells);
    self->data->index = SCROLL_TABLE(self, index);
    self->data->keys = SCROLL_TABLE(self, keys);

    self->layers = self->data->layers;
    self->groups = self->data->groups;
    self->unk0C = self->data->unk08;
    self->unk10 = self->data->unk0C;
    self->entries = self->data->entries;
    self->cells = self->data->cells;
    self->index = self->data->index;
    self->keys = self->data->keys;

    self->num[0] = self->data->num[0];
    self->num[1] = self->data->num[1];
    self->num[2] = self->data->num[2];

    self->cell.x = self->data->cell[0];
    self->cell.y = self->data->cell[1];
    self->cell.z = self->data->cell[2];

    self->min.x = self->data->min[0];
    self->min.y = self->data->min[1];
    self->min.z = self->data->min[2];

    self->max.x = self->data->max[0];
    self->max.y = self->data->max[1];
    self->max.z = self->data->max[2];

    ClearLinkedNodeList_12ECF0(self);
}

/* SN ProDG ee-gcc 2.95.3 matched TU. */

















__attribute__((section(".text.cMessDrawFont_setEnvInit")))
void cMessDrawFont_setEnvInit(void *p)
{
    unsigned char *d;
    unsigned char *e;

    *(int *)p = 0;
    cMessDrawFont_setBodyData(p, 0, 0, 0);
    cMessDrawFont_setRubyData(p, 0, 0);
    cMessDrawFont_setDrawCounter(p, 0, 0);
    cMessDrawFont_setDrawPos(p, 2, 0.0f, 0.0f);
    d = D_007474A0;
    if (*(int *)(d + 0x56C) == 0) {
        func_002AF668(p, 2.0f, -10.0f);
    } else {
        func_002AF668(p, 2.0f, -10.0f);
    }
    func_002AF678(p, 1.0f, 0.0f);
    e = D_007474A0;
    if (*(int *)(e + 0x56C) == 0) {
        func_002AF688(p, 1.0f, 1.0f);
        func_002AF698(p, 1.0f, 1.0f);
    } else {
        func_002AF688(p, 0.9f, 1.0f);
        func_002AF698(p, 0.9f, 1.0f);
    }
    func_002AF6A8(p, 3, 0);
    func_002AF6B8(p, 1);
    func_002AF708(p, -1);
    func_002AF710(p, 6, 0xFFFFFFFF);
    func_002AF720(p, 65535.0f);
}

/* sn-2.95.3-136 matched TU. */








#include "godhand/vu0.h"
#include "godhand/cGameObj.h"

typedef struct EmParam {
    /* 0x00 */ int f00;
    /* 0x04 */ int f04;
    /* 0x08 */ int f08;
    /* 0x0C */ int f0C;
    /* 0x10 */ float pos[4];
    /* 0x20 */ float f20;
    /* 0x24 */ unsigned int f24;
    /* 0x28 */ int f28;
    /* 0x2C */ int f2C;
    /* 0x30 */ unsigned char f30;
    /* 0x31 */ unsigned char f31;
    /* 0x32 */ unsigned char f32[14];
} EmParam;

static inline void cpy3(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

__attribute__((section(".text.func_002606E8")))
void func_002606E8(unsigned char *p, int kind)
{
    float pos[4];
    EmParam ep;
    EmParam *e;
    float tmp;
    int h;

    if ((*(int *)(p + 0x564) ^ 0x211) != 0) {
        return;
    }

    VU0_SQC2_VF0(pos, 0);
    if (cOmBase_countGroupsInAction211(p) >= 2) {
        return;
    }

    switch (kind) {
    default:
    case 0x200:
        pos[0] = -12.0200005f;
        pos[1] = 5.86199999f;
        pos[2] = -24.7800007f;
        tmp = 1.30899692f;
        break;
    case 0x203:
        pos[0] = 10.1000004f;
        pos[1] = 6.46000004f;
        pos[2] = -20.9400005f;
        tmp = -1.2566371f;
        break;
    }

    e = &ep;
    VU0_SQC2_VF0(pos, 0x20);
    h = *(unsigned short *)(p + 0x2FE);
    e->f31 = 0xFF;
    ep.f00 = h;
    cpy3(ep.pos, pos);
    ep.f20 = tmp;
    ep.f24 = 0x04080000;
    ep.f28 = kind;
    ep.f31 = 0xFF;
    ep.f30 = 0;
    ep.f2C = 0;
    if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
        if ((irand() & 3) == 0) {
            ep.f2C = 1;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) >= 5) {
            ep.f2C = 1;
        }
    }
    cEmManage_EntryEm(D_005864F0, &ep, 0, p);
}

/* sn-2.95.3-136 matched TU. */








__attribute__((section(".text.func_002464E0")))
void func_002464E0(void *a0)
{
    cGameObj *s2 = a0;
    int v0;
    int v1;
    int p1;
    int p2;
    int t0;

    s2->hitFlash = 3.0f;
    *(char *)((char *)s2 + 0x617) = 1;
    switch (s2->step) {
    case 0:
        *(char *)((char *)s2 + 0x1864) = 0;
        v0 = *(int *)((char *)s2 + 0x304);
        p1 = *(int *)(v0 + 0x2504) + v0;
        p2 = *(int *)(v0 + 0x2508) + v0;
        t0 = Obj0000_Get_Byte_17C3_NZ_2_276468(s2) & 0xFFFF;
        *(int *)((char *)s2 + 0x16D0) = *(int *)((char *)s2 + 0x16D0) & 0xDFFFFFFF;
        func_002A8578(s2, p1, p2, 0xA, 0.0f, t0, 0);
        s2->step = s2->step + 1;
    case 1:
        if (moveMotion(s2) != 0) {
            s2->step = s2->step + 1;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s2, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s2, 1.0f);
        break;
    case 2:
        *(char *)((char *)s2 + 0x1864) = 0;
        t0 = Obj0000_Get_Byte_17C3_NZ_2_276468(s2) & 0xFFFF;
        v1 = *(int *)((char *)s2 + 0x304);
        func_002A8578(s2, *(int *)(v1 + 0x24EC) + v1, *(int *)(v1 + 0x24F0) + v1,
                      0xA, 0.0f, t0, 0);
        s2->step = s2->step + 1;
    case 3:
        moveMotion(s2);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s2, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s2, 1.0f);
        if (*(int *)((char *)s2 + 0x16D0) & 0x20000000) {
            func_002705D8(s2);
        }
        break;
    }
}

/* sn-2.95.3-136 matched TU. */










__attribute__((section(".text.func_00247050")))
void func_00247050(void *a0)
{
    cGameObj *s0 = a0;
    int v1;
    int t0;

    *(char *)((char *)s0 + 0x617) = 1;
    switch (s0->step) {
    case 0:
        t0 = Obj0000_Get_Byte_17C3_NZ_2_276468(s0) & 0xFFFF;
        v1 = *(int *)((char *)s0 + 0x304);
        func_002A8578(s0, *(int *)(v1 + 0x10A8) + v1, *(int *)(v1 + 0x10AC) + v1,
                      0xA, 0.0f, t0, 0);
        *(float *)((char *)s0 + 0x600) = fRand1_1() * 150.0f + 150.0f;
        s0->step = s0->step + 1;
    case 1:
        moveMotion(s0);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        *(float *)((char *)s0 + 0x600) = *(float *)((char *)s0 + 0x600) - s0->speedRate;
        if (*(float *)((char *)s0 + 0x600) <= 0.0f) {
            s0->step = 2;
        }
        if (0.0f < *(float *)((char *)s0 + 0x16C0)) {
            func_002705D8(s0);
        }
        break;
    case 2:
        t0 = Obj0000_Get_Byte_17C3_NZ_2_276468(s0) & 0xFFFF;
        v1 = *(int *)((char *)s0 + 0x304);
        func_002A8578(s0, *(int *)(v1 + 0x11A8) + v1, *(int *)(v1 + 0x11B4) + v1,
                      0xA, 0.0f, t0, 0);
        if (*(void **)((char *)s0 + 0x6F0) != 0) {
            Obj1D00_SetState_6_E_a1(*(void **)((char *)s0 + 0x6F0), 0);
        }
        s0->step = s0->step + 1;
    case 3:
        if (moveMotion(s0) != 0) {
            s0->step = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    }
}
