/* sn-2.95.3-136 matched TU. */
#include "godhand/ColiseumBattle.h"
#include "godhand/cOmBase.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/DogRace.h"
#include "godhand/cScenario.h"
#include "godhand/cSnd.h"
#include "godhand/globals.h"
#include "godhand/cObj.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/Poker.h"
#include "godhand/drawQueue.h"

extern int D_005E8658;
extern void func_002BECB0();
extern int D_00747470;
extern void classFADE_kill(void *p);
extern void cGameObjSortEnt_unguardedLinearInsert();

__attribute__((section(".text.func_0014FF00")))
void func_0014FF00(DrawList *list, unsigned int prio, void *start, void *end)
{
    unsigned int count;
    unsigned int n;
    unsigned long *tag;
    long next;
    long v;

    count = list->num;
    n = (count < prio) ? count : prio;
    tag = list->tag[count - n];
    next = ((unsigned int *)tag)[1];    /* cast: the tag's upper word, its address (lwu) */
    /* (long)(int): an address goes into the upper word */
    *tag = ((long)(int)start << 32) | 0x20000000;
    v = *(long *)end;                   /* casts: end starts with its DMA tag */
    v = v & 0xFFFFFFF;
    v = v | 0x20000000;
    v = v | (next << 32);
    *(long *)end = v;
}

__attribute__((section(".text.func_001889C8")))
void func_001889C8(cObj *a0)
{
    long v0 = *(unsigned int *)((char *)a0 + 0x5B0);

    if (((v0 >> 1) & 1) == 0) {
        *(int *)((char *)a0 + 0x5B0) |= 1;
        a0->mode = 2;
        a0->step = 0;
        a0->stepArg = 0;
        a0->phase = 0;
    }
}

/* True when the object can be picked up: alive, not flagged unpickable, and either it drops an item for an ordinary actor type or flags2 bit 8 allows it. */
__attribute__((section(".text.func_001B79E0")))
long func_001B79E0(cOmBase *self)
{
    long v;
    long bit;
    int id;

    v = (unsigned int)self->flags0;
    bit = v >> 1 & 1;
    if (bit == 1) {
        return 0;
    }
    v = (unsigned int)self->flags2;
    bit = v >> 13 & 1;
    if (bit == 1) {
        return 0;
    }
    if (cOmBase_canItemDrop(self) == 1) {
        id = self->actorId;
        if (id < 0x3DA) {
            return 1;
        }
        if (id >= 0x3DE) {
            if (id != 0x3EA) {
                return 1;
            }
        }
    }
    v = (unsigned int)self->flags2;
    return v >> 8 & 1;
}

/* Drop this object's item once: set the dropped flag and spawn the item at its position. */
__attribute__((section(".text.func_001B7BB8")))
void func_001B7BB8(cOmBase *self)
{
    long v;
    long dropped;

    v = (unsigned int)self->flags0;
    dropped = v >> 4 & 1;
    if (dropped == 1) {
        return;
    }
    self->flags0 |= COMBASE_F0_DROPPED;
    if (cOmBase_canItemDrop(self) == 1) {
        if (self->dropItem != 0xFFFF) {
            cEmManage_CreateItem(&D_005864F0, self->pos, self->dropItem, 0);
        } else {
            cEmManage_CreateItem(&D_005864F0, self->pos, 0xFFFF, 0);
        }
    }
}

__attribute__((section(".text.func_001BFFE0")))
void func_001BFFE0(cObj *a0)
{
    long v0 = *(unsigned int *)((char *)a0 + 0x5B0);

    if (((v0 >> 1) & 1) == 0) {
        *(int *)((char *)a0 + 0x5B0) |= 1;
        a0->mode = 2;
        a0->step = 0;
        a0->stepArg = 0;
        a0->phase = 0;
    }
}

__attribute__((section(".text.func_001C24E8")))
void func_001C24E8(cGameObj *a0) {
    long v;

    *(char *)((char *)a0 + 0x2F6) = 4;
    *(char *)((char *)a0 + 0x660) = 1;
    *(char *)((char *)a0 + 0x2F4) = 0;
    *(char *)((char *)a0 + 0x2F5) = 0;
    *(int *)((char *)a0 + 0x630) = 0;
    v = *(unsigned int *)((char *)a0 + 0x5B0);
    if (((v >> 5) & 1) == 0) {
        cCoreSave_freeItem(&D_00569B70, *(unsigned short *)((char *)a0 + 0x662));
    } else {
        func_002BECB0(&D_005E8658, a0->name);
    }
}

__attribute__((section(".text.func_001C3B98")))
void func_001C3B98(cObj *a0)
{
    long v0 = *(unsigned int *)((char *)a0 + 0x5B0);

    if (((v0 >> 1) & 1) == 0) {
        *(int *)((char *)a0 + 0x5B0) |= 1;
        a0->mode = 2;
        a0->step = 0;
        a0->stepArg = 0;
        a0->phase = 0;
    }
}

__attribute__((section(".text.func_001D0C98")))
void func_001D0C98(unsigned char *a0, int a1)
{
    long v0 = *(unsigned int *)(a0 + 0x4);

    if (((v0 >> 1) & 1) == 0 && ((v0 >> 2) & 1) == 0) {
        if (a1 != 0) {
            *(int *)(a0 + 0x4) |= 4;
        } else {
            *(int *)(*(int *)a0 + 0x104) = 0;
            *(int *)(a0 + 0x4) |= 2;
        }
    }
}

__attribute__((section(".text.func_001D0D90")))
void func_001D0D90(int a0, int a1)
{
    char *p = (char *)a0;
    long v = *(unsigned int *)(p + 4);
    if (((v >> 1) & 1) == 0) {
        return;
    }
    if (((v >> 2) & 1) == 0) {
        if (a1 != 0) {
            *(int *)(p + 4) |= 4;
        } else {
            *(float *)(*(int *)p + 0x104) = 3.1415927f;
            *(int *)(p + 4) &= ~2;
        }
    }
}

__attribute__((section(".text.func_001D6DD0")))
void func_001D6DD0(BlackJackCard *card, int animate)
{
    long v0 = (unsigned int)card->flags;

    if (((v0 >> 3) & 1) == 0 && ((v0 >> 4) & 1) == 0) {
        if (animate != 0) {
            card->flags |= 0x10;
        } else {
            card->obj->heading = 0;
            card->flags |= 8;
        }
    }
}

__attribute__((section(".text.func_001D6EC8")))
void func_001D6EC8(BlackJackCard *card, int animate) {
    long v;

    v = (unsigned int)card->flags;
    if (((v >> 3) & 1) == 0) {
        return;
    }
    if (((v >> 4) & 1) == 0) {
        if (animate != 0) {
            card->flags = card->flags | 0x10;
        } else {
            card->obj->heading = 3.14159265358979f;
            card->flags = card->flags & ~8;
        }
    }
}

__attribute__((section(".text.func_001DBE18")))
void func_001DBE18(Poker *self, BlackJackCard **slot)
{
    BlackJackCard *list[POKER_DECK_NUM];
    int n;
    int i;
    BlackJackCard *p;
    int *q;
    BlackJackCard **c;
    long v;
    BlackJackCard *r;

    n = 0;
    i = 0;
    p = self->deck;
    q = &self->deck[0].flags;
    c = list;
    for (; i < POKER_DECK_NUM; i += 2, i -= 1, p++, q += 2) {
        v = (unsigned int)*q;
        if ((v & 1) == 0) {
            continue;
        }
        *c = p;
        n++;
        c++;
    }
    if (n != 0) {
        r = list[Casino_randRange(self, 0, n - 1)];
        *slot = r;
        r->flags &= ~1;
    }
}

__attribute__((section(".text.func_001EC820")))
void func_001EC820(DogRace *self)
{
    long v;
    DogRaceDog *p;

    /* unsigned: retail loads the flags with lwu (0x1EC830) */
    v = (unsigned int)self->unk54;
    if ((v >> 11 & 1) == 0) {
        p = func_001EC388(self, 0);
        if (p != 0) {
            /* unsigned here too: lwu (0x1EC854) */
            v = (unsigned int)p->flags;
            if ((v >> 2 & 1) == 0) {
                return;
            }
            self->se[2] = cSnd_SeCall(&D_005FEE00, 2, 3, &self->cam->eye.x, 0, 0);
            self->unk54 |= 0x800;
        }
    }
}

/* Kills the running screen fade, if the battle started one. */
__attribute__((section(".text.ColiseumBattle_KillFade")))
void ColiseumBattle_KillFade(ColiseumBattle *self)
{
    long t = self->flags;

    if (((t >> 1) & 1) == 0) {
        return;
    }
    classFADE_kill(&D_00747470);
    self->flags = (int)self->flags & ~COLISEUM_FLAG_FADE;
}

__attribute__((section(".text.func_001F44E0")))
void func_001F44E0(int a0)
{
    long v0 = *(unsigned int *)((char *)a0 + 0x54);
    if (((v0 >> 1) & 1) == 0) {
        return;
    }
    classFADE_kill(&D_00747470);
    *(int *)((char *)a0 + 0x54) &= ~2;
}

typedef struct {
    unsigned int lo;
    int hi;
} Elem;



__attribute__((section(".text.func_002A9210")))
void func_002A9210(Elem *a0, Elem *a1, int a2, int a3) {
    Elem tmp;

    while (a0 != a1) {
        tmp = *a0;
        cGameObjSortEnt_unguardedLinearInsert(a0, ((long)tmp.hi << 32) | tmp.lo, a3);
        a0 = a0 + 1;
    }
}

__attribute__((section(".text.cScenario_isOmBreak")))
/* 1 when the object counts as broken: missing, named in the break list,
 * or flagged gone. */
int cScenario_isOmBreak(cScenario *self, cOmBase *om)
{
    long v;
    int r;
    if (om == 0) {
        return 1;
    }
    if (func_002BED08(&D_005E8658, om->name) == 1) {
        return 1;
    }
    r = 0;
    v = (unsigned int)om->flags0;
    if ((v >> 1) & 1) {             /* COMBASE_F0_GONE */
        r = 1;
    }
    return r;
}

__attribute__((section(".text.ColiseumBattle_Main")))
void ColiseumBattle_Main(char *a0) {
    int i;
    short off;
    void (*fn)();
    long v;

    i = *(int *)(a0 + 4);
    off = *(short *)(D_003BE548 + i * 8);
    fn = *(void (**)())(D_003BE548 + i * 8 + 4);
    fn(a0 + off);
    v = *(unsigned int *)(a0 + 0x54);
    if (((v >> 2) & 1) == 0) {
        return;
    }
    D_005CAE40 = 0xF;
}
