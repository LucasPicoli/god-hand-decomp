/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cCockLastBossBar.h"
#include "godhand/cGameObj.h"
#include "godhand/gameWork.h"
#include "godhand/cIDBase.h"
#include "godhand/cSnd.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageManage.h"
#include "godhand/cOmBase.h"

extern void KillEffect(void *p, int a, int b);
extern void espSys_effDataRelease(void *a, int b);
extern void SetField214PtrThenInit_1B6F38(void *a, void *b);
extern char D_0042AA98[];
extern char D_007419A0[];
extern int cSnd_GetBgmData(int a0, int a1);
extern int cSaveLoad_openLoad(void *p);
extern char D_00747A88[];
extern char D_003C2648[];
extern int GuardedCall_00329FD0_329F98(void *h);
extern void func_00381D60(void *a, void *b, void *c);

/* Draw the last boss's bar when it has its data and a boss with hp left, is ready, no game flag
 * stops the displays and the save state's bit 0 is clear. */
__attribute__((section(".text.func_0013EBA0")))
void func_0013EBA0(cCockLastBossBar *self)
{
    cGameObj *boss;

    if (self->data == 0) return;
    boss = self->unk9C;
    if (boss == 0) return;
    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) return;
    if (GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) return;
    if (boss->hpMax == 0) return;
    if ((self->unkA0 & COCKLASTBOSSBAR_F_READY) == 0) return;
    if (cCoreSave_getStateBit0(&D_00569B70) != 0) return;
    if (GAMEWORK_AT(flags5E4) & 0x80000) return;
    cIDBase_trans(&self->base);
}

typedef void (*Fn)(void *, int);
typedef struct { short delta; short index; void *pfn; } VtEnt;

__attribute__((section(".text.func_002BA250")))
int func_002BA250(char *p)
{
    unsigned int i;
    char *e;
    int f;
    VtEnt *vt;

    for (i = 0; i < (unsigned int)*(int *)(p + 0x4); i++) {
        e = *(char **)(p + 0x0) + *(int *)(p + 0x8) * i;
        f = *(int *)e;
        if ((f & 0x603) != 0) {
            if ((f & 0x400) != 0) {
                if (e != 0) {
                    vt = *(VtEnt **)(e + 0x8);
                    ((Fn)vt[1].pfn)(e + vt[1].delta, 3);
                }
                *(int *)e = 0;
            } else if ((f & 0x200) != 0) {
                *(int *)e = f | 0x400;
            }
        }
    }
    return 1;
}

__attribute__((section(".text.func_001C91B0")))
void func_001C91B0(char *p, void *arg)
{
    void *d;

    *(void **)(p + 0x214) = (void *)D_0042AA98;

    d = *(void **)(p + 0x650);
    if (d != 0) {
        if (cDamageManage_ReleaseDamageGive(&D_00574380, d) != 0) {
            *(int *)(p + 0x650) = 0;
            *(int *)(p + 0x654) = -1;
        }
    }

    KillEffect(p, 8, 2);

    if (*(unsigned short *)(p + 0x2FE) == 0x3AE) {
        espSys_effDataRelease((void *)D_007419A0, 0x206);
    }

    if (*(void **)(p + 0x68C) != 0) {
        cOmBase_dieCommon(*(void **)(p + 0x68C));
        *(int *)(p + 0x68C) = 0;
    }

    SetField214PtrThenInit_1B6F38(p, arg);
}

typedef struct { int f0; int f4; int f8; unsigned short fC; unsigned short fE; } Arg;

/* Starts a BGM request on a node if the bank's data is ready. */
__attribute__((section(".text.cSnd_BgmNodeSet")))
int cSnd_BgmNodeSet(cSndBgmNode *node, int bank, int reqNo, int state, unsigned int param,
                    int wordA, int wordB)
{
    cSndBgmReq req;

    if (cBgmData_IsReady(cSnd_GetBgmData((int)&D_005FEE00, bank)) == 0) return 0;
    req.reqNo = reqNo;
    req.state = state;
    req.param = param;
    req.wordA = wordA;
    req.wordB = wordB;
    return cSndBgmNode_Setup(node, bank, &req, 1);
}

__attribute__((section(".text.func_00160F38")))
int func_00160F38(char *p)
{
    GameSys *g;
    unsigned long fx;
    unsigned long bit;
    int st;

    g = &D_00747A2C;
    if ((g->flags & 0x800) != 0) return 1;
    fx = g->flags598;
    if ((long)fx < 0) return 1;
    bit = (fx >> 6) & 1;
    if (bit) return 1;

    st = *(short *)(p + 0x52);
    if (st == 0) goto zero;
    if (st == 1) goto chk;
    goto clr;
zero:
    cSaveLoad_openLoad(*(void **)D_003C2648);
    *(unsigned short *)(p + 0x52) = *(unsigned short *)(p + 0x52) + 1;
chk:
    if ((*(int *)D_00747A88 & 0x40000000) != 0) return 0;
clr:
    D_00747A24 &= ~2;
    *(short *)(p + 0x52) = 0;
    return 1;
}

__attribute__((section(".text.func_0037FB70")))
void func_0037FB70(char *p)
{
    char *e = p + 0x348;
    char *g = p + 0x318;
    void *h;

    h = func_0032DCD0(*(int *)(e + 0x20), 0);
    if (GuardedCall_00329FD0_329F98(h) != 2) return;

    *(int *)(e + 0x0)  = func_0032E118(*(int *)(e + 0x20));
    *(int *)(e + 0x4)  = func_0032A530(h);
    *(int *)(e + 0x8)  = func_0032E1F0(*(int *)(e + 0x20));
    *(int *)(e + 0xC)  = func_0032E280(*(int *)(e + 0x20));
    *(int *)(e + 0x10) = func_0032E310(*(int *)(e + 0x20));

    func_00381D60(p, e, g);
    *(char *)(p + 0x2) = 1;
}
