/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDManager.h"

extern void ClearObjRef_1EE9A0(void *a0);
extern void func_001EDF60(void *a0);
extern void func_001ED660(void *a0);
extern void func_001ECBD0(void *a0);
extern void cHeap_free(void *a0, void *a1);
extern void func_001EB9F8(void *a0);

__attribute__((section(".text.DogRace_Release")))
void DogRace_Release(void *a0) {
    char *p = (char *)a0;
    char *q;
    int i;
    cIDManager *mgr;
    void *node;

    q = p + 0x5C;
    /* closes with bgez -> i >= 0 */
    for (i = 4; i >= 0; i--) {
        ClearObjRef_1EE9A0(q);
        q += 0x40;
    }

    func_001EDF60(p + 0x1B90);
    func_001ED660(p + 0x1840);
    func_001ECBD0(p + 0x210);

    mgr = *D_003C2384;
    mgr->pair[0x14].tex = 0;
    mgr->pair[0x14].data = 0;

    node = *(void **)(p + 0x2A0C);
    if (node != 0) {
        cHeap_free(*(void **)((char *)node - 0x20), node);
    }
    func_001EB9F8(p);
}
