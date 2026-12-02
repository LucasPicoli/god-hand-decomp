#include "godhand/cSnd.h"
#include "godhand/cIDManager.h"
#include "godhand/JukeBox.h"
#include "godhand/globals.h"
extern void cSnd_BgmEventFade(void *snd, int a1, float f12, float f13, float f14);
extern int cIDBase_release(void *p);
extern void cHeap_free(void *heap, void *block);

__attribute__((section(".text.JukeBox_Release")))
void JukeBox_Release(char *self)
{
    cIDManager *mgr;
    void *block;

    D_007474B0 = 0;
    cSnd_BgmEventFade(&D_005FEE00, *(int *)(self + 0x24), 20.0f, 0.0f, -1.0f);
    cIDBase_release(self + 0x30);
    mgr = D_003C2388;
    mgr->pair[JUKEBOX_ID_NO].tex = 0;
    mgr->pair[JUKEBOX_ID_NO].data = 0;
    block = *(void **)(self + 0x80);
    if (block != 0)
        cHeap_free(*(void **)((char *)block - 0x20), block);
}
