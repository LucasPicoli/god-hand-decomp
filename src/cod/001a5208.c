/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/seqNode.h"
#include "godhand/sndTiming.h"

extern unsigned short D_003F2060[];
extern void SetField380Bit2000ForTag_1B7300(void *a0, int a1, int a2);

/* sn-2.95.3-136: a list control stepping its per-slot values from pad flags. */
typedef struct ListSub {
    char unk00[4];
    unsigned char slot;                 /* 0x04 slot being edited */
    char unk05[3];
    short val[5];                       /* 0x08 */
    short idx[5];                       /* 0x12 */
} ListSub;

typedef struct ListCtl {
    char unk00[0x370];
    ListSub sub;                        /* 0x370 */
} ListCtl;

typedef struct ListPad {
    char unk00[0x2C];
    unsigned int mode;                  /* 0x2C bit 1: fast step */
    char unk30[8];
    int flags;                          /* 0x38 */
} ListPad;

#define LIST_FAST        0x2
#define LIST_COARSE      0x40000000
#define LIST_FINE_DOWN   0x8000
#define LIST_FINE_UP     0x2000



extern void func_00383A20(ListCtl *ctl, ListSub *sub);

/* Steps the edited slot of the list control by one or ten and refreshes it. */
__attribute__((section(".text.ListCtl_stepSlot")))
void ListCtl_stepSlot(ListCtl *ctl, ListPad *pad)
{
    ListSub *sub = &ctl->sub;
    short step = 1;
    int flags;

    if (pad->mode & LIST_FAST)
        step = 10;
    flags = pad->flags;
    if (flags < 0) {
        if (ctl->sub.val[sub->slot] >= step - 0x3C0)
            ctl->sub.val[sub->slot] = ctl->sub.val[sub->slot] - step;
        else
            ctl->sub.val[sub->slot] = -0x3C0;
        goto settle;
    }
    if (flags & LIST_COARSE) {
        if (ctl->sub.val[sub->slot] <= -step)
            ctl->sub.val[sub->slot] = step + ctl->sub.val[sub->slot];
        else
            ctl->sub.val[sub->slot] = 0;
settle: /* the duplicated tail was tried and is 4 B short (cross-jumped), so one shared label stays */
        sub->idx[sub->slot] = func_003807E0(ctl, sub->val[sub->slot]);
    } else if (flags & LIST_FINE_DOWN) {
        if (ctl->sub.idx[sub->slot] >= step)
            ctl->sub.idx[sub->slot] = ctl->sub.idx[sub->slot] - step;
        else
            ctl->sub.idx[sub->slot] = 0;
        sub->val[sub->slot] = D_003F2060[sub->idx[sub->slot]];
    } else {
        if ((flags & LIST_FINE_UP) == 0)
            return;
        if (ctl->sub.idx[sub->slot] <= 0x7F - step)
            ctl->sub.idx[sub->slot] = step + ctl->sub.idx[sub->slot];
        else
            ctl->sub.idx[sub->slot] = 0x7F;
        sub->val[sub->slot] = D_003F2060[sub->idx[sub->slot]];
    }
    func_00383A20(ctl, sub);
}

/* sn-2.95.3-136: a sound message node built from a playing sound, one per voice pair. */
typedef struct SndSrc {
    char unk00[2];
    unsigned short id;                  /* 0x02 */
    int handle;                         /* 0x04 */
    char unk08[6];
    unsigned char prio;                 /* 0x0E */
    char unk0F[3];
    unsigned short flags;               /* 0x12 */
    char unk14[4];
    int slot[0x44 / 4];                 /* 0x18 node handle per voice */
    unsigned short var5C;               /* 0x5C */
    unsigned short var5E;               /* 0x5E */
    unsigned short tab60[4];            /* 0x60 */
    unsigned short tab68[4];            /* 0x68 */
    unsigned short tab70[2];            /* 0x70 */
} SndSrc;

typedef struct SndRow {
    char unk00[7];
    unsigned char base;                 /* 0x07 */
} SndRow;




/* Queues a node for voice `voice` of the source; the node copies the source's per-voice tables. */
__attribute__((section(".text.SndMsg_buildVoiceNode")))
int SndMsg_buildVoiceNode(SndSrc *src, SndRow *row, unsigned int voice)
{
    SeqCmd *c;
    int code;

    src->slot[voice] = SdeSndIdNew();
    c = func_0037D170();
    if (c == 0)
        return -1;
    c->used = 1;
    c->owner = src->slot[voice];
    c->slotId = src->handle;
    c->flags = src->prio;
    c->mask = 2;
    c->all = -1;
    c->arg = 0;
    c->link = src->id;
    c->trkId = voice;
    c->plBitFlag = 0;
    c->plSteVol = src->tab60[voice >> 1];
    c->plSrdVol = src->tab68[voice >> 1];
    code = 0x17;
    c->plStePan = src->tab70[voice & 1];
    c->plDopPch = 0;
    c->tbl.bank = -1;
    c->tbl.reqNo = -1;
    c->tbl.smpNo = -1;
    c->tbl.chNo = row->base + voice;
    c->tbl.poly = 0;
    c->tbl.prioNo = 0x7F;
    c->tbl.srdType = 0;
    c->tbl.paraChg = 0;
    if (src->flags & 1)
        c->tbl.efx = 1;
    else
        c->tbl.efx = 0;
    c->tbl.flags = code;
    c->tbl.steVol = src->var5C;
    c->tbl.srdVol = src->var5E;
    c->tbl.stePan = src->tab70[voice & 1];
    c->tbl.srdDir = 0;
    c->tbl.rndPchL = 0;
    c->tbl.rndPchH = 0;
    c->tbl.dopPch = 0;
    c->tbl.tblIdx = -1;
    c->tbl.free[1] = 0;
    c->tbl.free[0] = 0;
    c->tbl.free[3] = 0;
    c->tbl.free[2] = 0;
    return 0;
}

#define SNDMIX_DEN   0x7F00             /* full scale of a level product */

/* Computes a voice's output level from the mixer settings, its gain and its pan. */
__attribute__((section(".text.SndMix_calcVoiceLevel")))
void SndMix_calcVoiceLevel(SeqNode *n)
{
    SndTiming *sys = &D_0076A790;
    int r = 0;

    if (sys->unk14 == 2) {
        n->vol = n->srdVol;
        n->gain = n->plSrdVol;
    } else {
        n->vol = n->steVol;
        n->gain = n->plSteVol;
    }
    if (n->vol == 0x80)
        n->vol = 0x7FFF;
    else
        n->vol = n->vol << 8;
    switch (n->kind) {
    case 9:
        r = sys->level[1] * n->vol / SNDMIX_DEN * n->fade.cur / SNDMIX_DEN;
        break;
    case 1:
        r = sys->level[1] * n->vol / SNDMIX_DEN * n->fade.cur / SNDMIX_DEN;
        break;
    case 2:
        if (n->cmdFlags & 1)
            r = sys->level[2] * n->gain / SNDMIX_DEN;
        else
            r = sys->level[3] * n->gain / SNDMIX_DEN;
        break;
    case 4:
        if (n->cmdFlags & 1)
            r = sys->level[4] * n->gain / SNDMIX_DEN;
        else
            r = sys->level[5] * n->gain / SNDMIX_DEN;
        r = r * n->vol / SNDMIX_DEN;
        break;
    }
    n->weight = r;
}

/* sn-2.95.3-136: set up a map object that gives and takes damage and collides as a sphere. */













#define OBJ_GIVE         0x620      /* give-damage unit handle */
#define OBJ_TAKE         0x624      /* take-damage unit handle */
#define OBJ_MTX_PTR      0x278      /* pointer to the first child record */
#define OBJ_MTX_FLAG     0x2B4      /* nonzero when OBJ_MTX_PTR is valid */
#define GIVE_SPHERE      2.0f
#define TAKE_SPHERE      2.5f
#define SOLID_RADIUS     0.3f
#define SOLID_SPHERE     1.9f
#define GIVE_HIT_KIND    0x55
#define GIVE_DAMAGE      100
#define HIT_SIZE         0x14

__attribute__((section(".text.cOmGiveTake_initSphere")))
int cOmGiveTake_initSphere(char *p)
{
    float buf[8] __attribute__((aligned(16)));
    float *sph;
    char *n;
    char *m;
    char *k;
    cCollisionSolidManage *solid;
    int flag;
    char *vt;

    func_001B6FB8((cOmBase *)p);
    *(cDamageGive **)(p + OBJ_GIVE) = cDamageManage_CreateDamageGive(&D_00574380, 2, (cGameObj *)p);
    if (*(int *)(p + OBJ_GIVE) != 0) {
        flag = *(unsigned char *)(p + OBJ_MTX_FLAG);
        *(int *)buf = flag;
        if (flag)
            n = **(char ***)(p + OBJ_MTX_PTR);
        else
            n = 0;
        buf[4] = 0.0f;
        buf[5] = 0.0f;
        buf[6] = 0.0f;
        sph = buf + 4;
        sph[3] = 1.0f;
        cDamageUnit_AddDamageCollSphere(*(cDamageUnit **)(p + OBJ_GIVE), (const struct cMatrix *)(n + 0x80), (const cVec *)sph, GIVE_SPHERE);
        *(short *)(*(int *)(p + OBJ_GIVE) + 0x46) = GIVE_HIT_KIND;
        *(int *)(*(int *)(p + OBJ_GIVE) + 0x4C) = GIVE_DAMAGE;
        cDamageUnit_SetDamageCollActive(*(cDamageUnit **)(p + OBJ_GIVE), 0);
    }
    *(cDamageTake **)(p + OBJ_TAKE) = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)p, 2);
    if (*(int *)(p + OBJ_TAKE) != 0) {
        flag = *(unsigned char *)(p + OBJ_MTX_FLAG);
        *(int *)buf = flag;
        if (flag)
            m = **(char ***)(p + OBJ_MTX_PTR);
        else
            m = 0;
        buf[3] = 1.0f;
        buf[0] = 0.0f;
        buf[1] = 0.0f;
        buf[2] = 0.0f;
        cDamageUnit_AddDamageCollSphere(*(cDamageUnit **)(p + OBJ_TAKE), (const struct cMatrix *)(m + 0x80), (const cVec *)buf, TAKE_SPHERE);
        *(int *)(*(int *)(p + OBJ_TAKE)) |= 1;
        cDamageUnit_SetDamageCollActive(*(cDamageUnit **)(p + OBJ_TAKE), 1);
    }
    solid = &D_00462FC0;
    *(short *)(p + 0x548) = HIT_SIZE;
    *(short *)(p + 0x54A) = HIT_SIZE;
    cCollisionSolidManage_CreateUnit(solid, (cGameObj *)p, 0, SOLID_RADIUS);
    flag = *(unsigned char *)(p + OBJ_MTX_FLAG);
    *(int *)buf = flag;
    if (flag)
        k = **(char ***)(p + OBJ_MTX_PTR);
    else
        k = 0;
    buf[3] = 1.0f;
    buf[0] = 0.0f;
    buf[1] = 0.0f;
    buf[2] = 0.0f;
    cCollisionSolidManage_CreateSphere(solid, (cGameObj *)p, (const struct cMatrix *)(k + 0x80), (const cVec *)buf, SOLID_SPHERE);
    SetField380Bit2000ForTag_1B7300(p, 0, 0);
    SetField380Bit2000ForTag_1B7300(p, 0x40, 0);
    *(int *)(p + 0x250) |= 0x10000;
    cOmBase_setMeshDispFromLayer(p, 0, 1);
    cOmBase_setMeshDispFromLayer(p, 0x40, 0);
    *(int *)(p + 0x5B8) |= 8;
    vt = *(char **)(p + 0x214);
    (*(void (**)(char *, cVec *))(vt + 0x74))(p + *(short *)(vt + 0x70), &D_00747B00);
    vt = *(char **)(p + 0x214);
    (*(void (**)(char *, cVec *))(vt + 0x7C))(p + *(short *)(vt + 0x78), &D_00747B00);
    return 1;
}
