/* cygnus-2.96: svm_SetCbSvrId, register a callback in the [8][6] callback table; a null name
 * falls back to the default label. */
#include "godhand/criCbTbl.h"

extern char D_00455F70[];
extern char D_00455F98[];
extern char D_00455FC0[];

__attribute__((section(".text.svm_SetCbSvrId")))
void svm_SetCbSvrId(unsigned int grp, unsigned int no, void *func, void *obj, void *name)
{
    CriCbEnt *cb;

    if (no >= CRICB_SLOTS) {
        SVM_CallErr1(D_00455F70);
        return;
    }
    if (grp >= CRICB_GROUPS) {
        SVM_CallErr1(D_00455F98);
        return;
    }
    cb = &D_00758620[grp][no];
    if (cb->func != 0)
        SVM_CallErr1(D_00455FC0);
    cb->func = func;
    cb->obj = obj;
    if (name != 0)
        cb->name = name;
    else
        cb->name = D_00455EF0;
}
