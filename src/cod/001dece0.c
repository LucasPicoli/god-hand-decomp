/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"
#include "godhand/PanelObj.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"

extern void cIDBase_initialize(void *p, int a, int b);
extern void cIDBase_restartAnim(void *p);
extern void CustomIDWork_Initialize(void *p, void *w);
extern void CustomIDWork_SetDisp(void *p, int f);
extern void CustomIDWork_SetMessNo(void *p, int n);
extern void func_001DEE60(void *p, int a, int b);
extern char *Obj0000_Get_Field_20_Plus_A1_Shifted3_1333B8(void *p, unsigned short i);
extern int cScrArray_SearchScroll(void *p, long v);
extern void HideModelMgr_ClearHiddenModelList(void *p);
extern char D_005CAE50[];
extern char D_00754C38[];
extern void func_003A52F0(void *d, int c, int n);
extern void func_001FC810(void *n, void *buf, int cnt);

/* The two heaps a buffer may come from, tried in order (rodata D_0044B288 and D_0044B28C). */
typedef struct { cHeap *heap[2]; } HeapPair;

__attribute__((section(".text.func_002B5AF8")))
void *func_002B5AF8(void *a0, int a1, unsigned int size)
{
    HeapPair heaps;
    char *res;
    int i;
    void *v;

    /* globals.h declares the table D_0044B288 as char[] */
    heaps = *(HeapPair *)D_0044B288;
    res = func_002B4FE8(a0, 0);
    if (res == 0) return 0;

    for (i = 0; i < 2; i++) {
        v = _MemoryAlloc(size, 0x80, heaps.heap[i]);
        if (v != 0) {
            /* res is the caller's two-word slot: the block, then its heap */
            *(void **)(res + 0x0) = v;
            *(cHeap **)(res + 0x4) = heaps.heap[i];
            return v;
        }
    }
    return 0;
}

__attribute__((section(".text.func_001DECE0")))
void func_001DECE0(PanelObj *p)
{
    int i;

    cIDBase_initialize(&p->id, 0x12, 1);
    cIDBase_restartAnim(&p->id);
    for (i = 0; i < PANEL_ELEM_NUM; i++) {
        CustomIDWork_Initialize(&p->elem[i], cIDBase_getIDWork(&p->id, i));
    }
    CustomIDWork_SetDisp(&p->elem[0], 0);
    CustomIDWork_SetMessNo(&p->elem[7], 0x1000);
    CustomIDWork_SetMessNo(&p->elem[9], 0x1001);
    CustomIDWork_SetMessNo(&p->elem[10], 0x1002);
    func_001DEE60(p, 0x11, 0);
}

__attribute__((section(".text.func_00307A60")))
void func_00307A60(void *p)
{
    char *m;
    char *e;
    int i;
    int r;

    m = *(char **)D_005CAE50;
    if (m != 0 && *(unsigned short *)(m + 0x2A) != 0) {
        i = 0;
        do {
            e = Obj0000_Get_Field_20_Plus_A1_Shifted3_1333B8((void *)D_005CAE50, i);
            if (e != 0 && *(int *)e != 0) {
                r = cScrArray_SearchScroll((void *)D_00754C38, *(long *)e);
                if (r != 0) {
                    *(int *)(e + 0x4) = r;
                    *(int *)(e + 0x0) = 0;
                }
            }
            i++;
        } while (i < *(unsigned short *)(m + 0x2A));
    }
    HideModelMgr_ClearHiddenModelList(p);
}

__attribute__((section(".text.func_001FDD38")))
int func_001FDD38(char *p, int key)
{
    int buf[0x14];
    char *n;
    char *o;
    int *q;
    int v;
    int i;

    func_003A52F0(buf, 0, 0x50);

    n = *(char **)(p + 0x3C);
    if (n == 0) goto ng;
    do {
        func_001FC810(n, buf, 0x14);
        i = 0;
        v = buf[0];
        if (v != 0) {
            q = buf;
            do {
                o = func_002BB138((char *)v + 0x14, 1);
                if (*(int *)(o + 0x30) == key) return 1;
                i++;
                q++;
                if (i >= 0x14) break;
                v = *q;
            } while (v != 0);
        }
        n = *(char **)(n + 0x24);
    } while (n != 0);
ng:
    return 0;
}
