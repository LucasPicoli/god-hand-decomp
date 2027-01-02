/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmThrow.h"
#include "godhand/cSnd.h"
#include "godhand/cDamageManage.h"
#include "godhand/cModelFn.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"
#include "godhand/cIDManager.h"
#include "godhand/cMessDrawFontCode.h"

extern void cSndMemHeap_ResetFirstBlk(void *);
extern void MessWin_closeIfNoEndCode(void *);
extern void func_002B45E8(void *);
extern void SdeStrPlay(int);

/* cOmBase_setTexChange — sn-2.95.3-136 */

/* Start a texture exchange on this object's model: the new texture is looked up by texKey. */
__attribute__((section(".text.cOmBase_setTexChange")))
void cOmBase_setTexChange(cOmBase *self, int arg) {
    self->texFlags |= 0x10000000;
    /* (cModel *): a cOmBase starts with cModel's fields. (void *): cModel.h has texSet as an int */
    cModel_setTextureExchange((cModel *)self, (void *)self->texSet,
        SearchData(self->pack, &D_00428A18, 0), arg);
}

/* cSndMemHeap_OpenRoot — sn-2.95.3-136 */

/* Sets up a sound heap that starts at an address and spans a size. Its parent is itself. */
__attribute__((section(".text.cSndMemHeap_OpenRoot")))
void cSndMemHeap_OpenRoot(cSndMemHeap *heap, int start, int size) {
    heap->self = heap;
    func_003A52F0(heap, 0, sizeof(heap->blk));
    heap->size = size;
    cSndMemHeap_ResetFirstBlk(heap);
    heap->parent = heap;
    heap->base = 0;
    heap->self->blk[0].top = start;
}

/* func_002B3B70 — sn-2.95.3-136 */

__attribute__((section(".text.func_002B3B70")))
int func_002B3B70(char *a0) {
    if (func_002AEF90(D_003C23A4) == 0 ||
        /* (cMessageWin *): a0 is a char * here, for its raw offsets */
        func_002B45F8((cMessageWin *)a0, *(unsigned short **)(a0 + 0x8C), 0x8000) == 0)
        MessWin_closeIfNoEndCode(a0);
    func_002B45E8(a0);
    *(char *)(a0 + 0xC) = 6;
    *(char *)(a0 + 0xD) = 0;
    *(char *)(a0 + 0xE) = 0;
    *(char *)(a0 + 0xF) = 0;
    return 2;
}

/* End a throw: release give if it has one; then die when unk640 is set,
 * otherwise call vtable entry 20. */
__attribute__((section(".text.func_001C8DD8")))
void func_001C8DD8(cOmThrow *self) {
    if (self->give != 0) {
        if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give) != 0) {
            self->give = 0;
            self->sphereId = -1;
        }
    }
    if (self->unk640 != 0) {
        cOmBase_dieCommon(&self->base);
        return;
    }
    CVCALL_FN(&self->base, 20, void (*)(void *))(CVCALL_THIS(&self->base, 20));
}

/* func_0037A5F0 — sn-2.95.3-136 */

__attribute__((section(".text.func_0037A5F0")))
void func_0037A5F0(char *a0) {
    char *p = a0 + 0xCC;
    int r;
    if (SdeStrStatusGetByWorkId(0) != 0) return;
    if (*(int *)(p + 0x40) == 2 && *(signed char *)(p + 0x7) == 0x2F) return;
    r = SdeStrOpen(0, p);
    *(int *)(a0 + 0xC) = r;
    if (r == 0) return;
    SdeStrPlay(0);
}
