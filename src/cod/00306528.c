/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/espSpawn.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"

/* Start effect id of the given kind on owner: find its EST data and have
 * func_003066D0 start the records that match param. param 0 means the default
 * parameters, follow EFFECT_FOLLOW_OWNER means owner. While SYSFLAG_SOFT_EVENT_BIT
 * is set, any kind but EFFKIND_SST also gets flag 0x2 in param, the caller's own
 * when it passed one. Returns 1 when effects are off or id is 0 (but not for EFFKIND_SST),
 * 0 when there is no data or it does not start with EST, otherwise func_003066D0's result. */
__attribute__((section(".text.SetEffect")))
int SetEffect(int kind, int id, cObj *owner, cEffectParam *param, int handle, cObj *follow)
{
    char name[16];                      /* filled and not read, as in retail (0x3065B8) */
    cEffectParam def;
    estHeader *est;
    estHeader *next;
    unsigned long sys;                  /* unsigned long: lw + dsrl, as 002a87e8.c */

    if (D_00747A78 & GAMEFLAG_EFFECT_OFF) {
        return 1;
    }
    if (id == 0 && kind != EFFKIND_SST) {
        return 1;
    }
    if (follow == EFFECT_FOLLOW_OWNER) {
        follow = owner;
    }
    est = func_00306030(D_007419A0, kind, id);
    next = est;                         /* without this copy it is 105 for 106 instructions */
    if (est == 0) {
        getEffTypeString(name, kind);
        return 0;
    }
    next++;                             /* past the header, to the records */
    if (est->magic != EST_MAGIC) {
        return 0;
    }
    cEffectParam_init(&def);
    def.unk70 = 0;
    def.unk72 = 0;
    def.unk74 = 0;
    def.unk78 = 0;
    if (param == 0) {
        param = &def;
    }
    sys = D_007474A0.flags5E4;
    /* without the == 1 it is 108 for 106 instructions */
    if (((sys >> SYSFLAG_SOFT_EVENT_BIT) & 1) == 1 && kind != EFFKIND_SST) {
        param->flags |= 2;
    }
    return func_003066D0(est->body.num, (espSpawn *)next, owner, follow, param, kind,
                         handle, id);
}
