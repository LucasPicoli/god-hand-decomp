/* sn-2.95.3-136 matched TU. */
#include "godhand/cOm60.h"
#include "godhand/cOmBase.h"
#include "godhand/cSnd.h"
#include "godhand/cGameObj.h"
#include "godhand/newlibString.h"
#include "godhand/sideCounter.h"

extern char D_0061B7C0[];
extern char D_0071B7C0[];
extern char D_0071B840[];
extern char D_0071B8C0[];
extern void func_00307060(char *a0);

__attribute__((section(".text.setAlphaScrollLayer")))
void setAlphaScrollLayer(int a0, float f12) {
    void **a1;
    char *obj;
    a1 = D_00754C38.list.v->begin;
    if (a1 != D_00754C38.list.v->end) {
        do {
            obj = *a1;
            if (a0 == *(unsigned char *)(obj + 0x2FD)) {
                *(float *)(obj + 0x24C) = f12;
                /* (char *): the entry is an object, read by a raw offset */
                *(float *)((char *)*a1 + 0x31C) = f12;
            }
            a1++;
        } while (a1 != D_00754C38.list.v->end);
    }
}

/* Move the object to a new position: copy it into posA and the live position, then request a model resync (flags2 bit 4). */
__attribute__((section(".text.func_001B7E50")))
void func_001B7E50(cOmBase *self, cVec *newPos) {
    cVec *a;
    cVec *live;
    a = &self->posA;
    if (a != newPos) {
        self->posA.x = newPos->x;
        a->y = newPos->y;
        a->z = newPos->z;
    }
    live = self->pos;
    if (live != a) {
        live->x = self->posA.x;
        live->y = a->y;
        live->z = a->z;
    }
    self->flags2 = self->flags2 | COMBASE_FLAG_FALL;
}

__attribute__((section(".text.func_001FFF30")))
int func_001FFF30(void *a0, short a1, float *a2, unsigned char a3, float f, int t0, unsigned char t1) {
    *(short*)((char*)a0 + 0x14) = a1;
    *(float*)((char*)a0 + 0x4) = a2[0];
    *(float*)((char*)a0 + 0x8) = a2[1];
    *(float*)((char*)a0 + 0xC) = a2[2];
    *(float*)((char*)a0 + 0x10) = f;
    *(unsigned char*)((char*)a0 + 0x16) = (unsigned char)0xFF;
    *(unsigned char*)((char*)a0 + 0x17) = a3;
    *(int*)((char*)a0 + 0x18) = t0;
    *(unsigned char*)((char*)a0 + 0x3A) = t1;
    return cDoor_setDoorJump(a0);
}

/* Stores pos as the object's position copy and writes it through to the live
 * position (each copy is skipped when both point at one vector). */
__attribute__((section(".text.cGameObj_setPos")))
void cGameObj_setPos(cGameObj *self, float *pos) {
    float *copy = &self->posA.x;
    float *live;
    if (copy != pos) {
        copy[0] = pos[0];
        copy[1] = pos[1];
        copy[2] = pos[2];
    }
    live = (float *)self->pos;
    if (live != copy) {
        live[0] = copy[0];
        live[1] = copy[1];
        live[2] = copy[2];
    }
}

__attribute__((section(".text.cOm59_setParent")))
void cOm59_setParent(void *a0, int a1, int a2, float *a3, float *t0) {
    float *d1 = (float*)((char*)a0 + 0x9B0);
    float *d2;
    *(int*)((char*)a0 + 0x9A0) = a1;
    *(int*)((char*)a0 + 0x9A4) = a2;
    if (d1 != a3) {
        d1[0] = a3[0];
        d1[1] = a3[1];
        d1[2] = a3[2];
    }
    d2 = (float*)((char*)a0 + 0x9C0);
    if (d2 != t0) {
        d2[0] = t0[0];
        d2[1] = t0[1];
        d2[2] = t0[2];
    }
}

__attribute__((section(".text.func_001B15C8")))
void func_001B15C8(cOm60 *self, int parent, int part, float *ofs, float *rot) {
    float *d1 = (float*)((char*)self + 0x610);
    float *d2;
    *(int*)((char*)self + 0x600) = parent;
    *(int*)((char*)self + 0x604) = part;
    if (d1 != ofs) {
        d1[0] = ofs[0];
        d1[1] = ofs[1];
        d1[2] = ofs[2];
    }
    d2 = (float*)((char*)self + 0x620);
    if (d2 != rot) {
        d2[0] = rot[0];
        d2[1] = rot[1];
        d2[2] = rot[2];
    }
}

/* Phase 11 of D_003BDC80, the cOmHitStagger phase table func_001AF098 runs:
 * set unk531 to -1 and release the object. */
__attribute__((section(".text.func_001B15A8")))
void func_001B15A8(cOmBase *self)
{
    self->unk531 = -1;
    cOmBase_dieCommon(self);
}

/* Mode 1 of D_003BDE88, the cOmFallGimmick mode table func_001C9860 runs:
 * set unk531 to -1 and release the object. */
__attribute__((section(".text.func_001CF140")))
void func_001CF140(cOmBase *self)
{
    self->unk531 = -1;
    cOmBase_dieCommon(self);
}

/* Gives a chunk back to a heap: merges its block into the next one and marks the block unused. */
__attribute__((section(".text.cSndMemHeap_Free")))
void cSndMemHeap_Free(cSndMemHeap *heap, int addr) {
    cSndMemBlk *blk;
    cSndMemBlk *next;
    if (addr == 0) return;
    if (heap->self == 0) return;
    blk = cSndMemHeap_FindBlk(heap, addr);
    next = blk->next;
    next->prev = blk->prev;
    next->freeSize = next->freeSize + (blk->size + blk->freeSize);
    if (blk->prev != 0) {
        blk->prev->next = next;
    }
    blk->base = 0;
}

__attribute__((section(".text.InitEspWork")))
void InitEspWork(void) {
    func_003A52F0(D_0061B7C0, 0, 0x100000);
    func_003A52F0(D_0071B7C0, 0, 0x80);
    func_003A52F0(D_0071B840, 0, 0x80);
    func_003A52F0(D_0071B8C0, 0, 0x80);
}

struct Node_001aad88 {
    struct Node_001aad88 *prev;
    struct Node_001aad88 *next;
    int pad;
    int key;
};

__attribute__((section(".text.func_00306FF8")))
void func_00306FF8(char *a0, struct Node_001aad88 *a1) {
    struct Node_001aad88 *a2 = (struct Node_001aad88 *)(a0 + 0x4200);
    if (a2 != 0) {
        do {
            if ((unsigned int)a1->key < (unsigned int)a2->key) {
                struct Node_001aad88 *p = a2->prev;
                a1->next = a2;
                a1->prev = p;
                p->next = a1;
                a2->prev = a1;
                goto done;
            }
            if (a2->next == 0) {
                a2->next = a1;
                a1->prev = a2;
                a1->next = 0;
                goto done;
            }
            a2 = a2->next;
        } while (1);
    }
done:
    func_00307060(a0);
}
