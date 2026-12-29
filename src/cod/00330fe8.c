/* cygnus-2.96 matched TU. */
#include "godhand/criCbTbl.h"
#include "godhand/iopReq.h"
#include "godhand/mwsfsvr.h"

extern void srd_reset_obj(void);
extern int mwsfd_ExecSvrHndl(int *hn);

/* cri_srd.c SRD_Create. cygnus-2.96 with -freorder-blocks dropped. */

/* srd_create_cnt; volatile keeps the lui+addiu address and the slot order retail has */
extern volatile int D_003D8470;



/* Takes the one sector-read object if it is free; NULL when it is in use. */
__attribute__((section(".text.SRD_Create")))
IopReq *SRD_Create(void)
{
    IopReq *srd;
    IopReq *srdhn;

    srdhn = 0;
    Forward33B568_33B688();
    srd = &D_003D8410;
    if (srd->used == 0) {
        srd_reset_obj();
        srd->used = 1;
        srd->unk03 = -1;
        srd->state = SRD_STAT_IDLE;
        D_003D8470++;
        srd->break_flg = 0;
        srdhn = srd;
    }
    Forward33B5C8_33B6B8();
    return srdhn;
}

/* cygnus-2.96, -freorder-blocks dropped. hn points at a handle whose first word is its id. */
#define MWSFSVR_ON  1               /* D_003EC7DC: the server runs */

extern int D_003EC7DC;              /* server state, also the id a live handle carries */
extern char D_00459378[];           /* error text for a null handle */

extern int func_00349720(int *hn);       /* the handle's word at 0x60 */



/* The id read through a volatile pointer: reorg then leaves the bnez slot empty, as retail does. */
static __inline__ int HandleId(volatile int *hn)
{
    return *hn;
}

/* With the server running, hands a live handle to mwsfd_ExecSvrHndl unless one
 * of the two server owners already holds its id. Returns 0 otherwise. */
__attribute__((section(".text.mwSfdExecSvrHndl")))
int mwSfdExecSvrHndl(int *hn)
{
    int on = D_003EC7DC;
    int id;

    if (on != MWSFSVR_ON)
        return 0;
    if (hn == 0) {
        MWSFSVM_Error(D_00459378);
        return 0;
    }
    id = HandleId(hn);
    if (id != on)
        return 0;
    if (func_00349720(hn) == id)
        return 0;
    if (MWSFD_GetReqSvrBdrLib() == id) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(hn);
}
