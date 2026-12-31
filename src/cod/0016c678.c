/* sn-2.95.3-136 matched TU. */

#include "godhand/cOmBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cCamManager.h"
#include "godhand/cWorldLight.h"
#include "godhand/pl00.h"
#include "godhand/cComboEdit.h"

extern void Obj0000_Set_D_007474A0_Fields_5D8_5E0(void *self);
extern void AddToActiveList_138F40(void *list, int arg);
extern int cIDBase_release(void *idBase);
extern void func_00161590(void *self);
extern void Forward2D9458_2D98A0(void *p);

/* Closes the screen: hands the player back, releases the three id bases,
 * clears the host's two words and tells the list to move on. */
__attribute__((section(".text.Screen_closeAndRestorePlayer")))
void Screen_closeAndRestorePlayer(cComboEdit *self)
{
    cIDManager *mgr;
    Obj0000_Set_D_007474A0_Fields_5D8_5E0(self);
    AddToActiveList_138F40(&D_00463050, 0);
    cVec_copy3(&self->player->base.rot, &self->target);
    self->player->base.drawKind = CMODEL_KIND_PER_NODE;
    pl00_SubscreenMode(self->player, 0);
    cIDBase_release(&self->inputBase);
    cIDBase_release(&self->listBase);
    cIDBase_release(self);
    mgr = *D_003C2384;
    mgr->pair[5].tex = 0;
    mgr->pair[5].data = 0;
    func_00161590(self);
    Forward2D9458_2D98A0(&D_00604700);
}
