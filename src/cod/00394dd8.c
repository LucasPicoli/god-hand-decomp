/* sn-2.95.3-136: snDllLoaded, module load/start: resolves the module, links it, reports the result and runs its start callback. */
#include "godhand/regTbl.h"
#include "godhand/globals.h"
#include "godhand/iopModStop.h"
#include "godhand/newlibStdio.h"
extern int check_dll(RegTbl *m);
extern int add_relmod(int arg, RegTbl *m);

__attribute__((section(".text.snDllLoaded")))
int snDllLoaded(RegTbl *m, int *res)
{
    int r;
    int id;

    if (res)
        *res = 0;
    r = check_dll(m);
    if (r != 0)
        return r;
    func_003951C0();
    r = relocate_dll(m, (int)m); /* (int): the base is an address, held as an int */
    if (r != 0) {
        func_003951D0();
        return r;
    }
    if (res && m->ptrCount)
        *res = (int)m->ptrs;        /* (int): the caller gets the address as an int */
    id = add_relmod(m->unk14, m);
    r = id >= 0 ? 0 : 6;
    func_003951D0();
    if (r != 0)
        return r;
    if (D_003F8528 == 0)
        func_003951B0();
    else if (D_003F8528 == 1)
        func_003A6A20(D_0045DBD8, id, D_003F5520.ent[id].a, D_003F5520.ent[id].key,
                      D_003F5520.ent[id].check, D_003F5520.ent[id].a);
    if (m->start)
        m->start();
    return 0;
}
