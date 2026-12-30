/* sn-2.95.3-136 matched TU. */
#include "godhand/cRoomSave.h"
#include "godhand/cEmManage.h"
#include "godhand/heapArena.h"
#include "godhand/cFont.h"

extern char D_0044BAB0[];
extern int D_00747A88;


/* Counts the listed enemies with the given enemy number. */
__attribute__((section(".text.func_002919C0")))
int func_002919C0(cEmManage *self, int unused, int emNo) {
    cEmSlot *slot = self->list.top;
    int count = 0;

    while (slot != 0) {
        cEmActor *em = slot->em;
        if (em != 0) {
            if (em->emNo == emNo) {
                count = count + 1;
            }
        }
        slot = slot->next;
    }
    return count;
}

/* Stores a position and starts the wait that goes with it. */
__attribute__((section(".text.func_00291FE8")))
void func_00291FE8(cEmManage *self, cVec *pos, int wait)
{
    cVec_copy3(&self->unk520, pos);
    self->unk530 = wait;
}

/* Starts the 15-frame unk539 wait and returns 1; returns 0 while it runs. */
__attribute__((section(".text.func_00292F18")))
int func_00292F18(cEmManage *self)
{
    if (self->unk539 != 0) {
        return 0;
    }
    self->unk539 = 0xF;
    return 1;
}

/* Counts unk53E down to 0. */
__attribute__((section(".text.func_002949C8")))
void func_002949C8(cEmManage *self)
{
    if (self->unk53E != 0) {
        self->unk53E = self->unk53E - 1;
    }
}

/* sn-2.95.3-136 */
__attribute__((section(".text.func_00299348")))
void func_00299348(char *p)
{
    *(long *)(p + 0x140C8) = 0;
    *(int *)(p + 0x140A8) = 0;
    *(int *)(p + 0x140AC) = 0;
    *(int *)(p + 0x140B0) = 0;
    *(int *)(p + 0x140A4) = 0;
}

/* sn-2.95.3-136 */
__attribute__((section(".text.func_002A4C00")))
unsigned char func_002A4C00(char *p, unsigned short i)
{
    char *q = p + (i >> 12) * 16;
    char *r = (char *)((i & 0xFFF) * 4 + *(int *)(q + 0x4));

    return *(unsigned char *)(r + 0x8);
}

__attribute__((section(".text.func_002A4FA0")))
void func_002A4FA0(cFont *self) {
    int v;

    self->state.mode = 5;
    /* (int), (char *): the end is rounded up to 16 as a number, and kind holds the same one */
    v = ((int)self->state.cur + 0xF) & 0xFFFFFFF0;
    self->state.cur = (char *)v;
    self->state.kind = v;
}

/* One free block over the whole arena: the header at its base, owned by the arena. */
__attribute__((section(".text.func_002A94F0")))
void func_002A94F0(cHeap *self) {
    self->head->next = 0;
    self->head->prev = 0;
    self->head->usedSize = sizeof(cHeapBlk);
    self->head->freeSize = self->size - sizeof(cHeapBlk);
    self->head->heap = self;
}

/* Link blk into self's block list after `after`. */
__attribute__((section(".text.func_002A9620")))
void func_002A9620(cHeap *self, cHeapBlk *blk, cHeapBlk *after)
{
    blk->next = after->next;
    blk->heap = self;
    blk->prev = after;
    if (after->next != 0) {
        after->next->prev = blk;
    }
    after->next = blk;
}

__attribute__((section(".text.func_002A9860")))
int func_002A9860(int a0,int a1){if(a1!=0){int b=*(int*)(a0+4);int v=*(int*)(a1+b+4);if(v==0)return 0;return v-b;}{int t=*(int*)(a0+0x14);if(t==0)return 0;return t-*(int*)(a0+4);}}

__attribute__((section(".text.func_002B2400")))
void func_002B2400(char *p) {
    unsigned char s = *(unsigned char *)(p + 0xC);

    *(int *)(p + 0x14) |= 0x40;
    if ((unsigned int)(s - 6) < 2) {
        return;
    }
    /* SWEEP-BEGIN */
    *(unsigned char *)(p + 0xF) = 0;
    *(unsigned char *)(p + 0xD) = 0;
    *(unsigned char *)(p + 0xE) = 0;
    *(unsigned char *)(p + 0xC) = 6;
/* SWEEP-END */
}

__attribute__((section(".text.func_002B3BE0")))
int func_002B3BE0(char *p) {
    int f = *(int *)(p + 0x14) | 0x800;
    int g;

    *(int *)(p + 0x14) = f;
    if ((f & 0x100) != 0) {
        g = f & ~0x800;
        g = g & ~0x100;
        *(int *)(p + 0x14) = g;
        return 0;
    }
    return 1;
}

__attribute__((section(".text.func_002BA178")))
char *func_002BA178(char *p, int sz, int flag) {
    *(int *)(p + 0x8) = (sz + 0xF) & 0xFFFFFFF0U;
    *(char **)(p + 0x18) = D_0044BAB0;
    *(char *)(p + 0xC) = flag;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x10) = 0;
    return p;
}

/* sn-2.95.3-136 */


__attribute__((section(".text.func_002BF518")))
void func_002BF518(char *p)
{
    if (D_00747A88 >= 0) {
        *(unsigned char *)(p + 0x0) = 5;
        *(unsigned char *)(p + 0x1) = 0;
        *(unsigned char *)(p + 0x2) = 0;
        *(unsigned char *)(p + 0x3) = 0;
    }
}

/* sn-2.95.3-136 */
__attribute__((section(".text.func_002BF540")))
void func_002BF540(char *p)
{
    if (*(signed char *)(p + 0x1) == 0) {
        *(unsigned char *)(p + 0x0) = 5;
        *(unsigned char *)(p + 0x1) = 0;
        *(unsigned char *)(p + 0x2) = 0;
        *(unsigned char *)(p + 0x3) = 0;
    }
}

__attribute__((section(".text.func_002C3190")))
int func_002C3190(char *p, unsigned char bit) {
    int *m = *(int **)(p + 0x68);
    int r = 1;

    if (m != 0) {
        if ((m[bit >> 5] & (0x80000000U >> (bit & 0x1F))) != 0) {
            r = 0;
        }
    }
    return r;
}

__attribute__((section(".text.func_002C5028")))
cRoomSaveRow *func_002C5028(void *unused, unsigned short room)
{
    cRoomSaveRow *row = D_003C26C0;

    while (row->room != ROOMSAVE_NO_PAGE) {
        if (row->room == room)
            return row;
        row++;
    }
    return 0;
}
