/* cygnus-2.96 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cObjSimple.h"
#include "godhand/sideCounter.h"
#include "godhand/cSnd.h"
#include "godhand/cOm1f.h"
#include "godhand/cOmb3.h"
#include "godhand/cSceAtManager.h"
#include "godhand/globals.h"
#include "godhand/cTaskWork.h"
#include "godhand/adxbObj.h"
#include "godhand/ADXStm.h"
#include "godhand/eeKernel.h"

extern int D_00747A0C;

/* cygnus-2.96 */
__attribute__((section(".text.CasinoWork_SetWarmUpRoom")))
void CasinoWork_SetWarmUpRoom(char *p, int a, short b, short c, float f)
{
    *(int *)(p + 0x4) = a;
    *(float *)(p + 0x8) = f;
    *(short *)(p + 0xC) = b;
    *(short *)(p + 0xE) = c;
    *(int *)(p + 0x0) |= 1;
}

/* cygnus-2.96 */
__attribute__((section(".text.cCoreSave_setGameDifficulty")))
void cCoreSave_setGameDifficulty(cCoreSave *self, int difficulty)
{
    cCoreSaveData *data = self->data;

    if (data != 0) {
        if ((unsigned int)difficulty < 3) {
            data->difficulty = difficulty;
        }
    }
}

/* Pick texture pack `i` for the texture swap (ignored when negative). */
__attribute__((section(".text.cObjSimple_SetPackIndex")))
void cObjSimple_SetPackIndex(cObjSimple *self, int i)
{
    if (i >= 0) {
        self->texChangeIdx = i;
        self->texChangeOn = 1;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.cOl40_setVitalMax")))
void cOl40_setVitalMax(char *p, int v)
{
    *(short *)(p + 0x62C) = v;
    *(short *)(p + 0x61E) = v;
    *(short *)(p + 0x62E) = v;
    *(short *)(p + 0x620) = v;
    *(short *)(p + 0x630) = v;
    *(short *)(p + 0x622) = v;
    *(short *)(p + 0x632) = v;
    *(short *)(p + 0x624) = v;
}

/* Set the box the object roams in. */
__attribute__((section(".text.cOm1f_setMoveRange")))
void cOm1f_setMoveRange(cOm1f *self, float x, float y, float z, float w)
{
    self->moveRange[0] = x;
    self->moveRange[1] = y;
    self->moveRange[2] = z;
    self->moveRange[3] = w;
}

/* cygnus-2.96 */
__attribute__((section(".text.cOmb3_SetNextPoint")))
void cOmb3_SetNextPoint(cOmb3 *self, unsigned short n)
{
    if (n < self->nodeNum) {
        self->node = n;
    }
}

/* cygnus-2.96. Put unit's hit kind back to the one before its last change and clear its
 * data. self is unused. */
__attribute__((section(".text.cSceAtManager_AtDataReset")))
void cSceAtManager_AtDataReset(cSceAtManager *self, cSceAtUnit *unit)
{
    unsigned char v;

    if (unit != 0) {
        v = unit->prevHitKind;
        if (v != 0) {
            unit->hitKind = v;
            unit->prevHitKind = 0;
        }
        unit->data44 = 0;
        unit->dataC = 0;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.cSnd_SetBgmLevel")))
void cSnd_SetBgmLevel(cSnd *self, int bank, int reqNo, int weight, float time)
{
    self->curBank = bank;
    self->curReq = reqNo;
    self->curWt = weight;
    self->unk124 = time;
}

__attribute__((section(".text.func_00150738")))
void func_00150738(float *d,float *a,float *b){d[0]=a[0]+b[0];d[1]=a[1]+b[1];d[2]=a[2]+b[2];d[3]=1.0f;}

__attribute__((section(".text.func_00150778")))
void func_00150778(float *d,float *a,float *b){d[0]=a[0]-b[0];d[1]=a[1]-b[1];d[2]=a[2]-b[2];d[3]=1.0f;}

__attribute__((section(".text.func_001F8A88")))
void func_001F8A88(float *o,float a,float b,float c,float d,float e,float f){float hb=(b-a)*0.5f;float hd=(d-c)*0.5f;float hf=(f-e)*0.5f;o[0]=hb+a;o[3]=hb;o[1]=hd+c;o[4]=hd;o[2]=hf+e;o[5]=hf;}

/* cygnus-2.96 */
__attribute__((section(".text.func_0026EB00")))
void func_0026EB00(char *p)
{
    *(int *)(p + 0x24C) = 0;
    *(float *)(p + 0x1704) = 1.0f;
    *(int *)(p + 0x250) |= 0x10;
}

/* cygnus-2.96 */
__attribute__((section(".text.func_002A96C0")))
int func_002A96C0(int a, int b, int c)
{
    int t = a + 7;

    int nc = -c;

    t += c;
    t &= nc;
    return t * b;
}

/* cygnus-2.96 */


__attribute__((section(".text.func_002B12D8")))
float func_002B12D8(void)
{
    float r = 26.0f;

    if (D_00747A0C != 0) {
        r = 32.0f;
    }
    return r;
}

/* cygnus-2.96 */
__attribute__((section(".text.func_002B4598")))
void func_002B4598(char *p)
{
    if (*(int *)(p + 0xB8) != 1) {
        *(int *)(p + 0xB8) = 1;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.func_002C53A8")))
SideCounter *func_002C53A8(SideCounter *self)
{
    self->list.v = 0;
    self->unk10 = 1.0f;
    self->on = 0;
    self->side = 0;
    return self;
}

/* cygnus-2.96 */


/* Puts a BGM node at the head of the active list. */
__attribute__((section(".text.cSndBgmNode_Link")))
void cSndBgmNode_Link(cSndBgmNode *node)
{
    node->next = D_005FEE00.bgmHead;
    if (D_005FEE00.bgmHead != 0) {
        D_005FEE00.bgmHead->prev = node;
    }
    D_005FEE00.bgmHead = node;
}

/* Resets block 0 of a heap to one free block that spans the whole heap.
   Every store is an int store through a freshly read self pointer: the pointer is
   reloaded after each store, as retail does (a typed pointer store lets it stay cached). */
#define CSND_HEAP_BLK0(heap) ((cSndMemBlk *)*(int *)&(heap)->self)
#define CSND_BLK0_SET(heap, field, v) (*(int *)&CSND_HEAP_BLK0(heap)->field = (int)(v))
__attribute__((section(".text.cSndMemHeap_ResetFirstBlk")))
void cSndMemHeap_ResetFirstBlk(cSndMemHeap *heap)
{
    CSND_BLK0_SET(heap, prev, 0);
    CSND_BLK0_SET(heap, next, 0);
    CSND_BLK0_SET(heap, size, 0);
    CSND_BLK0_SET(heap, freeSize, heap->size);
    CSND_BLK0_SET(heap, owner, heap);
    CSND_BLK0_SET(heap, top, 0);
    CSND_BLK0_SET(heap, base, 0);
}

/* cygnus-2.96 */


/* Puts a voice at the head of the playing list. */
__attribute__((section(".text.cSndSeVoice_Link")))
void cSndSeVoice_Link(cSndSeVoice *voice)
{
    voice->next = D_005FEE00.voiceHead;
    if (D_005FEE00.voiceHead != 0) {
        D_005FEE00.voiceHead->prev = voice;
    }
    D_005FEE00.voiceHead = voice;
}

__attribute__((section(".text.cSeData_Init")))
char *cSeData_Init(char *p) {
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x10) = 0;
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x18) = 0;
    *(int *)(p + 0x1C) = 0;
    *(int *)(p + 0x20) = 0;
    *(int *)(p + 0x24) = 0;
    *(int *)(p + 0x28) = -1;
    *(int *)(p + 0x3C) = -1;
    return p;
}

__attribute__((section(".text.func_002D5918")))
void func_002D5918(char *p) {
    /* SWEEP-BEGIN */
    *(short *)(p + 0xC) = 2;
    *(void **)(p + 0x24) = (void *)TaskFnWork_runAndExit;
    *(int *)(p + 0x28) = *(int *)(p + 0x10);
    *(int *)(p + 0x2C) = *(int *)(p + 0x8);
    *(int *)(p + 0x34) = *(unsigned short *)(p + 0x1C);
    *(char **)(p + 0x30) = D_00468CF0;
/* SWEEP-END */
}

/* cygnus-2.96 */
__attribute__((section(".text.func_002D65D0")))
void func_002D65D0(char *p, float *out)
{
    char *q = *(char **)(p + 0x4);

    if (q != 0) {
        if (out != 0) {
            *out = *(float *)(q + 0x6C);
        }
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.func_002DF938")))
void func_002DF938(void *a, char *b)
{
    if (a != 0) {
        if (b != 0) {
            *(void **)(b + 0x58) = a;
        }
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.func_00318440")))
int func_00318440(char *p)
{
    *(int *)(p + 0x254) |= 0x8000000;
    *(int *)(p + 0x4A8) |= 0x10000000;
    return 1;
}

/* cygnus-2.96 */
__attribute__((section(".text.func_00328178")))
int func_00328178(char *p)
{
    if (*(int *)(p + 0x8) == 0) {
        return 0;
    }
    return *(int *)(p + 0x58);
}

/* cygnus-2.96 */
__attribute__((section(".text.func_00328488")))
void func_00328488(ADXStm *stm, int sct)
{
    if (sct >= 0) {
        stm->nsct2 = sct;
    } else {
        stm->nsct2 = stm->nsct;
    }
}

__attribute__((section(".text.AIXSJD_GetTotalNumSmpl")))
int AIXSJD_GetTotalNumSmpl(char *p) {
    int n = *(int *)(p + 0x2B0);
    int sum = 0;
    int *q;

    if (n > 0) {
        q = (int *)(p + 0x2BC);
        do {
            sum += *q;
            q += 4;
        } while (--n != 0);
    }
    return sum;
}

__attribute__((section(".text.conv_cmp")))
int conv_cmp(char c) {
    char r = c;

    if ((unsigned int)(c - 0x61) < 0x1A) {
        r = c - 0x20;
    }
    return (c == 0x5C) ? 0x2F : r;
}

/* cygnus-2.96 */



__attribute__((section(".text.dvCiSetRdMode")))
void dvCiSetRdMode(int a, int b, int c, int d)
{
    D_003D9DD4 = d;
    D_003D9DD0[0] = a;
    D_003D9DD0[1] = b;
    D_003D9DD0[2] = c;
}

/* cygnus-2.96 */
__attribute__((section(".text.htci_getnumtr_upper")))
int htci_getnumtr_upper(char *p)
{
    unsigned long a = (long)*(int *)(p + 0x28) << 11;
    unsigned long b = *(unsigned long *)(p + 0x8);

    if (b < a) {
        a = b;
    }
    return (long)a >> 32;
}

__attribute__((section(".text.pl2enc_Reset"))) void pl2enc_Reset(void *enc) {
    int i;
    char *a0 = enc;
    int *p = *(int **)(a0 + 8);
    int *q = *(int **)(a0 + 0xC);
    for (i = 0; i < 0x60; i++) {
        p[i] = 0;
        q[i] = 0;
    }
    *(int *)(a0 + 0x14) = 0;
    *(int *)(a0 + 0x18) = 0x40;
}

__attribute__((section(".text.func_00342958")))
int func_00342958(int *a, int *b, int *c) {
    *a = 0x249E4;
    *b = 0x9C40;
    *c = 0x800;
    return *a + *b + *c;
}

/* cygnus-2.96 */
__attribute__((section(".text.MWSKG_Create")))
char *MWSKG_Create(char *p, unsigned int i)
{
    if (i < 0x8C) {
        return 0;
    }
    *(int *)p = 1;
    return p;
}

__attribute__((section(".text.mwsffrm_SaveFrmDetail")))
void mwsffrm_SaveFrmDetail(int a0,int a1){int t=*(int*)(a1+0x3C);a0+=0x88;*(int*)(a0+0)=*(int*)(a1+0x58);*(int*)(a0+4)=*(int*)(a1+0x5C);*(int*)(a0+8)=*(signed char*)(a1+0x6C);*(int*)(a0+0xC)=*(signed char*)(a1+0x6D);*(int*)(a0+0x10)=*(signed char*)(a1+0x6E);*(int*)(a0+0x14)=t;*(int*)(a0+0x18)=*(int*)(a1+0x40);*(int*)(a0+0x1C)=0;}

__attribute__((section(".text.func_00348210")))
int func_00348210(int *a, int *b, int *c) {
    *a = 0x249E4;
    *b = 0x9C40;
    *c = 0x800;
    return *a + *b + *c;
}
