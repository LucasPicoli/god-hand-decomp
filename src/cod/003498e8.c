/* cygnus-2.96: build a request block for the handle's player, submit it with the block's own
 * two words at 0x44/0x48, then commit through func_0035F698. */
#include "godhand/mwsfd.h"
#include "godhand/mwsfPlay.h"
extern void MWSFSFX_CnvFrmInfToSfx(MwsfdHn *h, MwsfPlayRec *frm, char *req);
extern int SFX_Make1PlaneCftDstBuf(void *ply, char *req, void *dst, char *rep, int a3, int a4,
                                  int a5, int a6);
extern void func_0035F698(void *ply, char *req, char *rep);

__attribute__((section(".text.func_003498E8")))
void func_003498E8(MwsfdHn *h, MwsfPlayRec *frm, void *dst)
{
    char req[0xA0];
    char rep[0x70];
    void *ply = h->sfx;

    MWSFSFX_CnvFrmInfToSfx(h, frm, req);
    SFX_Make1PlaneCftDstBuf(ply, req, dst, rep, 0, 0, *(int *)(req + 0x44), *(int *)(req + 0x48));
    func_0035F698(ply, req, rep);
}
