/* sn-2.95.3-136 matched TU. */

#include "godhand/cBgmData.h"
#include "godhand/cSnd.h"
#include "godhand/globals.h"
#include "godhand/Poker.h"

extern void func_00297C88(void *ev, int id);
extern cBgmData *cSnd_GetBgmData(void *snd, int idx);
extern void cBgmData_LoadNamed(cBgmData *data, int slot, char *name);
extern int cObj_isStepActive(void *obj);

/* Royal flush: when all five cards share a suit and the sorted ranks are 0, 9, 10, 11, 12
 * (A, 10, J, Q, K), mark all five and return 1; otherwise return 0. */
__attribute__((section(".text.PartHolder_markIfSequence")))
int PartHolder_markIfSequence(Poker *self)
{
    unsigned short nSuit[4];
    unsigned short x[5];
    unsigned short y[5];
    BlackJackCard **p;
    int i;

    func_001DBF18(self, &nSuit[0], &nSuit[1], &nSuit[2], &nSuit[3]);
    if (nSuit[0] == POKER_HAND_NUM || nSuit[1] == POKER_HAND_NUM ||
        nSuit[2] == POKER_HAND_NUM || nSuit[3] == POKER_HAND_NUM) {
        Poker_groupRanks(self, &x[0], &y[0], &x[1], &y[1], &x[2], &y[2], &x[3], &y[3],
                         &x[4], &y[4]);
        if (x[0] == 0 && x[1] == 9 && x[2] == 10 && x[3] == 11 && x[4] == 12) {
            p = self->hand;
            for (i = POKER_HAND_NUM - 1; i >= 0; i--) {
                (*p++)->flags |= POKER_HAND_F_MARK;
            }
            return 1;
        }
    }
    return 0;
}

extern char D_00586AF0[];               /* cEvent */



#define STAGE_NUM  3

/* Count the finished stages and start the BGM of that count: event 0x1001 plus its named track for one stage, 0x1002 for two, 0x1003 for three. */
__attribute__((section(".text.EventBgm_startByStageCount")))
void EventBgm_startByStageCount(void)
{
    int n;
    int i;

    n = 0;
    for (i = 0; i < STAGE_NUM; i++) {
        if (D_003C0548[i] != 0) {
            n++;
        }
    }
    switch (n) {
    case 1:
        func_00297C88(D_00586AF0, 0x1001);
        cBgmData_LoadNamed(cSnd_GetBgmData(&D_005FEE00, 1), 1, D_0044AC00);
        break;
    case 2:
        func_00297C88(D_00586AF0, 0x1002);
        cBgmData_LoadNamed(cSnd_GetBgmData(&D_005FEE00, 1), 1, D_0044AC08);
        break;
    case 3:
        func_00297C88(D_00586AF0, 0x1003);
        cBgmData_LoadNamed(cSnd_GetBgmData(&D_005FEE00, 1), 1, D_0044AC10);
        break;
    }
}

typedef struct ObjList {
    char unk00[4];
    char **begin;                       /* 0x04 first object pointer */
    char **end;                         /* 0x08 one past the last */
} ObjList;

extern ObjList *D_00754C58;             /* the room's object list */

#define OBJ_FLAG_SKIP_A  0x8000
#define OBJ_FLAG_SKIP_B  0x80000000
#define ACTOR_ITEM_FIRST  0x300
#define ACTOR_ITEM_END    0x500
#define ACTOR_TARGET      0x3D1         /* the item actor this search looks for */

/* 1 when lo <= k < hi. */
static __inline__ long inrange(unsigned short k, int lo, int hi)
{
    long c;
    int t;
    c = 0;
    if (k >= lo) {
        t = (k < hi);
        c = t;
    }
    return c;
}

/* First live item object of actor 0x3D1 for which cObj_isStepActive answers nonzero, or 0. */
__attribute__((section(".text.ObjList_findActor3D1")))
char *ObjList_findActor3D1(void)
{
    char **p = D_00754C58->begin;
    char **end = D_00754C58->end;
    char **cur;
    char *obj;
    unsigned short k;

    for (; p != end; ) {
        cur = p++;
        obj = *cur;
        if (*(unsigned int *)(obj + 0x250) & OBJ_FLAG_SKIP_A) continue;
        if (*(unsigned int *)(obj + 0x250) & OBJ_FLAG_SKIP_B) continue;
        k = *(unsigned short *)(obj + 0x2FE);
        if (!(inrange(k, ACTOR_ITEM_FIRST, ACTOR_ITEM_END) & 0xFF)) continue;
        if ((k ^ ACTOR_TARGET) != 0) continue;
        if (cObj_isStepActive(obj) != 0) return obj;
    }
    return 0;
}
