/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criCbTbl.h"

extern volatile int D_003E9970[];

typedef int (*Fp)(void *obj);




__attribute__((section(".text.SVM_ExecSvrFunc")))
int SVM_ExecSvrFunc(int idx) {
    volatile int *flag = &D_003E9970[idx];
    CriCbEnt *e = D_00758620[idx];
    int acc = 0;
    int i = CRICB_SLOTS - 1;
    do {
        Fp fp = e->func;
        void *obj = e->obj;
        e++;
        if (fp) {
            int r;
            *flag = 1;
            r = fp(obj);
            *flag = 0;
            acc |= r;
        }
    } while (--i >= 0);
    D_003E9950[idx]++;
    return acc;
}
