/* sn-2.95.3-136 matched TU. */

#include "godhand/iopModStop.h"
#include "godhand/newlibStdio.h"
#include "godhand/regTbl.h"

/* Take tbl out of the list of loaded modules, run its stop hook, unregister it and its active
 * symbols, and report it through the debugger hook or printf, as D_003F8528 selects. */
__attribute__((section(".text.snDllUnload")))
int snDllUnload(RegTbl *tbl)
{
    RegTbl **link = &D_003F852C;
    RegEnt *ent;
    int id;
    int n;

    while (*link != 0 && *link != tbl) {
        link = &(*link)->next;
    }
    if (*link == 0) {
        return IOPMOD_ERR_UNKNOWN;
    }
    *link = (*link)->next;
    if (tbl->fini != 0) {
        tbl->fini();
    }
    id = remove_relmod(tbl);
    if (id < 0) {
        return IOPMOD_ERR_UNLINK;
    }
    func_003951C0();
    ent = tbl->ents;
    for (n = tbl->count; n != 0; n--) {
        if (ent->active != 0) {
            undefine_symbol(ent->name, ent->id);
        }
        ent++;
    }
    snDllCacheFlush();
    func_003951D0();
    if (D_003F8528 == 0) {
        func_003951B0();
    } else if (D_003F8528 == 1) {
        func_003A6A20(D_0045DC00, id);
    }
    return 0;
}
