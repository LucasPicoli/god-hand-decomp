/* sn-2.95.3-136 matched TU. */

#include "godhand/cNode.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/globals.h"
#include "godhand/cObj.h"
#include "godhand/cMovie.h"
#include "godhand/heapArena.h"
#include "godhand/espSys.h"
#include "godhand/newlibString.h"
#include "godhand/cIDManager.h"
#include "godhand/ptrVec.h"
#include "godhand/sideCounter.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/mwsfsvr.h"
#include "godhand/StreamBuf.h"
#include "godhand/cObjBaseFn.h"

extern int ClearField5B4IfFlagUnset_1B76B0(int self);
extern void func_001B76D8(void *self);
extern void PtrVec_create(void *counter, int value);
extern void func_00150098(int step);
extern void Forward149400_1492E8(int step);
extern void mwPlySetTimerCh(int arg);
extern void mwPlySetMallocFn(void *alloc, void *free, void *obj);
extern void func_002B48A0(void);
extern void func_002B48C8(void);
extern void func_002D34A8(StreamBuf *rec);
extern int func_002D3210(StreamBuf *rec);

/* Once per weapon (waterHit): cast a line from posA to pos; when the hit
 * surface (flags at hit+4) has bit 0x400 (water), spawn effect 0x55 at the
 * hit point and play sound 0x50 at pos, then set waterHit. */

#define SURFACE_WATER  0x400
#define FRAME ((char *)&hit - 0x30)

__attribute__((section(".text.LineObj_checkWaterHit")))
void LineObj_checkWaterHit(cOmWeapon *self) {
    LineHit hit;
    if (self->waterHit == 0) {
        cVec *v = &hit.point;
        int one;
        VU0_SQC2_VF0(FRAME, 0x30);
        one = 1;
        if (ChkLine(&self->base.posA, self->base.pos, v, 0, 7, 0,
                    &hit.rec, 1, 0, 0, 0, 0, one) != 0
            && (hit.rec->flags & SURFACE_WATER) != 0) {
            SetEffectPos(0, 0x55, 0, v, 1.0f, -1);
            cSnd_SeCall(&D_005FEE00, 2, 0x50, &self->base.pos->x, 0, 0);
            self->waterHit = one;
        }
    }
}

/* Run the state handler of the object: the state byte (0x2F4) indexes a copy
 * of the 4-entry table D_004297B8. An entry holds a this-adjustment
 * (delta), an index and a table offset (u.delta2). An index >= 0 reads the handler
 * from the object's own table (entry index - 1 of the table at self + offset,
 * pointer in the high word, adjustment in the low half), otherwise the
 * handler is the pointer stored at entry + 4. Then run func_001B76D8. */

typedef struct StateTable {
    cPmf e[4];
} StateTable;

extern StateTable D_004297B8;

__attribute__((section(".text.StateObj_runHandler")))
void StateObj_runHandler(void *a0)
{
    cObj *s0 = a0;
    StateTable tbl;
    char *e;
    int i8;
    int f0;
    int type;
    int arg;
    int (*fp)(int);
    long entry;
    if (ClearField5B4IfFlagUnset_1B76B0((int)s0) == 0) return;
    tbl = D_004297B8;
    i8 = s0->mode * 8;
    e = (char *)&tbl + i8;
    type = *(short *)(e + 2);
    if (type >= 0) {
        int base = *(int *)((char *)s0 + *(short *)(e + 4));
        entry = *(long *)(base + type * 8 - 8);
        fp = (int (*)(int))(int)(entry >> 32);
    } else {
        fp = *(int (**)(int))((char *)&tbl + i8 + 4);
    }
    f0 = tbl.e[s0->mode].delta;
    if (type >= 0)
        arg = (short)entry + f0;
    else
        arg = f0;
    fp((int)((char *)s0 + arg));
    func_001B76D8(s0);
}

/* Set up the pools of the game from the data record found in D_00747A4C with
 * the name table D_0044AD60: four counters (sums and sizes of the first two
 * halfwords, 0x80 and the second halfword), three arenas (sized by
 * count * 0x380 + 0x20, by the word at 0xC and by the word at 0x4, each
 * taken from the heap D_003C3CF0), then the two follow-up steps with the
 * halfwords at 0x10 and 0x12. */
typedef struct PoolInfo {
    short count;                        /* 0x00 */
    short extra;                        /* 0x02 */
    int sizeB;                          /* 0x04 */
    int unk08;                          /* 0x08 */
    int sizeA;                          /* 0x0C */
    short stepA;                        /* 0x10 */
    short stepB;                        /* 0x12 */
} PoolInfo;

#define ENTRY_SIZE    0x380
#define ENTRY_HEADER  0x20
#define POOL_ALIGN    0x10
#define SIZE_BUF      0x80

extern PoolInfo *D_00747A4C;

__attribute__((section(".text.System_initPools")))
void System_initPools(void *self, int room) {
    PoolInfo *info;
    int n;
    info = (PoolInfo *)SearchData(D_00747A4C, D_0044AD60, 0);
    PtrVec_create(&D_00754C30, info->count + info->extra);
    PtrVec_create(&D_00754C38, info->count);
    PtrVec_create(&D_00754C50, SIZE_BUF);
    PtrVec_create(&D_00754C58, info->extra);
    n = info->count * ENTRY_SIZE + ENTRY_HEADER;
    Arena_init(&D_00754C20, _MemoryAlloc(n, POOL_ALIGN, D_003C3CF0), n, 0);
    Arena_init(&D_00754240, _MemoryAlloc(info->sizeA, POOL_ALIGN, D_003C3CF0), info->sizeA, 0);
    Arena_init(&D_00754C10, _MemoryAlloc(info->sizeB, POOL_ALIGN, D_003C3CF0), info->sizeB, 0);
    func_00150098(info->stepA);
    Forward149400_1492E8(info->stepB);
}

/* Init the movie manager: set the track table D_005E7E30, clear the
 * counters, hand the movie library a 59.94 fps setup record, set it up with
 * the allocator hooks func_002B48A0 and func_002B48C8, then free the three
 * tracks and clear the three player handles. */
#define MOVIE_FPS   59.94f


extern void mwPlyInitSfdFx(SfdInitPrm *setup);

__attribute__((section(".text.MoviePool_init")))
void MoviePool_init(cMovie *self) {
    SfdInitPrm setup;
    int *slot;
    cMovieTrack *node;
    int i;
    self->count = 0;
    self->unk14 = 0;
    self->busyMask = 0;
    slot = self->player;
    i = MOVIE_TRACK_NUM - 1;
    self->track = D_005E7E30;
    func_003A52F0(&setup, 0, 0x20);
    setup.time.fps = MOVIE_FPS;
    setup.time.num = 1;
    setup.time.latency = 1;
    setup.time.decSvr = SFD_DEC_SVR_IDLE;
    mwPlyInitSfdFx(&setup);
    mwPlySetTimerCh(-1);
    mwPlySetMallocFn((void *)func_002B48A0, (void *)func_002B48C8, 0);
    node = self->track;
    do {
        FreeResourceNode_2D3710(node);
        i--;
        node++;
        *slot++ = 0;
    } while (i >= 0);
}

/* Step cur to the next of the table's 16 entries that func_002D3210 accepts (returns 1). Tries
 * at most 15 entries; if none is accepted cur is cleared. Does nothing
 * when cur is 0 or its entry is already accepted; an entry
 * that is accepted is announced again with func_002D34A8 and re-tested. */
#define RING_TRIES  BANKTAB_ENTRY_NUM
#define ACCEPTED    1

__attribute__((section(".text.Ring_stepToAccepted")))
void Ring_stepToAccepted(BankTable *self) {
    int tries;
    StreamBuf *end;
    StreamBuf *start;
    int accepted;
    if (self->cur == 0)
        return;
again:
    func_002D34A8(self->cur);
    if (func_002D3210(self->cur) != 0)
        return;
    tries = 1;
    end = self->entry + BANKTAB_ENTRY_NUM;
    start = self->entry;
    accepted = ACCEPTED;
    do {
        self->cur = self->cur + 1;
        if (!(self->cur < end))
            self->cur = start;
        if (func_002D3210(self->cur) == accepted)
            goto again;
        tries++;
    } while (tries < RING_TRIES);
    self->cur = 0;
}

/* Aim at the lock-on target: read three vectors of the object (base, offset
 * from LinkObj_halfSpan, field B0), add the offset and the third into one
 * point, pass the point to cNode_setTranslationFromWorld, run the lock-on call, then pass
 * the base vector to cNode_setTranslationFromWorld. */

__attribute__((section(".text.LockOn_aimAtTarget")))
void LockOn_aimAtTarget(void *self)
{
    cVec base;                          /* sp+0x00 */
    cVec point;                         /* sp+0x10 */
    cVec offset;                        /* sp+0x20 */
    cVec third;                         /* sp+0x30 */
    cVec sum;                           /* sp+0x40 */
    cVec *sumAt;

    base = StoreVecFromFieldB0_2B6160(self);
    LinkObj_halfSpan(&offset, self);
    third = StoreVecFromFieldB0_2B6160(self);
    /* point = offset + third; retail forms the sum's address first (0x2F54AC) and copies the sum
     * through it (0x2F54C8). The pointer is our guess: with CVEC_INIT_ADD, 12 words differ (of
     * 40). */
    sumAt = &sum;
    CVEC_COPY(sum, &offset);
    CVEC_ADD_TO(sum, &third);
    CVEC_COPY(point, sumAt);
    cNode_setTranslationFromWorld(self, &point.x);
    LinkObj_callLockOn(self);
    cNode_setTranslationFromWorld(self, &base.x);
}
