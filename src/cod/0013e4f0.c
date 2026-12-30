/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cCockItem.h"
#include "godhand/globals.h"
#include "godhand/adxm.h"
#include "godhand/adxInit.h"
#include "godhand/newlibString.h"
#include "godhand/newlibStdio.h"
#include "godhand/seqNode.h"
#include "godhand/gameWork.h"

extern void func_00326020(int a0);
extern void ADX_InitHandlers(void *p);
extern int ADXPS2_LoadFcacheDvd(void *p);
extern void Obj3260_Tramp_00336E88_D148(int a0, int a1);
extern void ADXT_Init(void);
extern void AIXP_Init(void);
extern void Obj3290_SetGlobal_D003D1400(int a0);
extern void func_0032BAF0(const char *s);
extern void Obj3290_Tramp_003313F0_9278(int a0);
extern void ADXT_SetOutputMono(int a0);
extern int D_0071B7C0[];
extern int D_0071B840[];
extern int D_0071B8C0[];
extern unsigned char D_0061B7C0[];

struct SA { void *f0; int f4; int f8; int fC; };
struct SC { void *f0; int f4; void *f8; int fC; };

__attribute__((section(".text.func_002CA220")))
void func_002CA220(void)
{
    struct SA a;
    AdxDvdCfg b;
    struct SC c;
    AdxmInitArg d;

    func_00326020(2);
    func_003A6A20(D_0044CDE0);
    func_003A52F0(&a, 0, sizeof(a));
    a.f0 = D_0044CE00;
    a.f4 = 0;
    ADX_InitHandlers(&a);
    func_003A52F0(&b, 0, sizeof(b));
    b.rootDir = 0;
    b.unk04 = 0;
    b.unk08 = 0;
    b.unk0C = 0;
    b.unk10 = 0;
    ADXPS2_SetupDvdFs(&b);
    func_003A52F0(&c, 0, sizeof(c));
    c.f0 = D_0044CE10;
    c.f4 = 0x20;
    c.f8 = D_00601F80;
    c.fC = 0x668;
    ADXPS2_LoadFcacheDvd(&c);
    func_003A52F0(&d, 0, sizeof(d));
    d.a = 1;
    d.b = 8;
    d.d = 0x10;
    d.e = 0x12;
    d.prio = 0x18;
    d.g = 0x60;
    ADXM_SetupThrd(&d);
    Obj3260_Tramp_00336E88_D148(0xA, 0);
    ADXT_Init();
    AIXP_Init();
    Obj3290_SetGlobal_D003D1400(1);
    func_0032BAF0(D_0044CE20);
    Obj3290_Tramp_003313F0_9278(1);
    if (SdeSystemOutModeGet() == 0)
        ADXT_SetOutputMono(1);
}

__attribute__((section(".text.func_0013E4F0")))
void func_0013E4F0(cCockItem *self)
{
    char *g;
    unsigned long fl;
    unsigned long bit;

    fl = D_00747A24;
    bit = (fl >> 3) & 1;
    if (bit) return;
    g = (char *)&D_00747A24; /* (char *): g is a char * here, for its raw offsets */
    if (*(int *)(g + 0x8) < 0) return;
    if (self->ent[0] == 0) return;
    if (cCoreSave_getKeyCardNum(&D_00569B70) > 0) {
        self->ent[0]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->ent[0]->number = cCoreSave_getKeyCardNum(&D_00569B70);
    } else {
        self->ent[0]->flags |= IDENT_FLAG_NO_DRAW;
    }
    if (cCoreSave_getKeyNum(&D_00569B70) > 0) {
        self->ent[1]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->ent[1]->number = cCoreSave_getKeyNum(&D_00569B70);
    } else {
        self->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
    }
    cIDBase_move(&self->base);
    if (self->ticket == 0) return;
    if (self->ticketNumber != 0) {
        cIDBase_getIDWork(&self->ticketBase, 0)->flags &= ~IDENT_FLAG_NO_DRAW;
        cIDBase_getIDWork(&self->ticketBase, 0)->number = self->ticketNumber;
    } else {
        cIDBase_getIDWork(&self->ticketBase, 0)->flags |= IDENT_FLAG_NO_DRAW;
    }
    cIDBase_move(&self->ticketBase);
    if (self->showSecond == 1) {
        cIDBase_getIDWork(&self->ticketBase, 1)->flags &= ~IDENT_FLAG_NO_DRAW;
        cIDBase_getIDWork(&self->ticketBase, 1)->number = self->ticketNumber;
    } else {
        cIDBase_getIDWork(&self->ticketBase, 1)->flags |= IDENT_FLAG_NO_DRAW;
    }
    cIDBase_move(&self->ticketBase);
}

__attribute__((section(".text.func_002FBA60")))
void func_002FBA60(int a0, int a1, unsigned char a2)
{
    char *p;
    char *q;
    int i;
    unsigned int mask;
    int w;

    for (i = 0; i < 0x400; i++) {
        w = (unsigned int)i >> 5;
        mask = 0x80000000u >> (i & 0x1F);
        if ((D_0071B7C0[w] & mask) == 0) goto next;
        if ((D_0071B840[w] & mask) != 0) goto next;
        if ((D_0071B8C0[w] & mask) != 0) goto next;
        p = (char *)D_0061B7C0 + i * 0x400;
        if (*(int *)(p + 0x10C) != a1) goto next;
        if (*(int *)(p + 0x108) != a0) goto next;
        q = *(char **)(p + 0xF0);
        (*(void (**)(char *, int))(q + 0x34))(p + *(short *)(q + 0x30), a2);
next: ;
    }
}
