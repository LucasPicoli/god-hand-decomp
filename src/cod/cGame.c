#include "godhand/cGame.h"
#include "godhand/cEmManage.h"

/* TU: cGame - recovered C++ class. */
#include "include_asm.h"

/* Release every enemy and start the heap-release wait (5 frames). */
__attribute__((section(".text.cGame_setReleaseActiveHeap")))
void cGame_setReleaseActiveHeap(cGame *self) {
    cEmManage_ReleaseEmAll(&D_005864F0);
    self->heapWait = 5;
}
