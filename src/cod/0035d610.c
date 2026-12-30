/* cygnus-2.96 */
#include "godhand/sfh.h"

extern SfhLib D_00766C90;
extern int Obj35D0_IsField0Zero_D7A8(SfhObj *o);
extern void Obj35D0_SetFields_1_a1_a2_D740(SfhObj *o, void *a, void *b);

__attribute__((section(".text.SFH_Create")))
SfhObj *SFH_Create(void *a, void *b)
{
    SfhObj *obj = 0;
    SfhObj *tbl;
    int num;
    int cnt;
    int i;

    num = D_00766C90.num;
    cnt = D_00766C90.cnt;
    tbl = D_00766C90.tbl;
    if (cnt >= num) return 0;
    for (i = 0; i < num; i++) {
        obj = &tbl[i];
        if (Obj35D0_IsField0Zero_D7A8(obj) != 0) break;
    }
    Obj35D0_SetFields_1_a1_a2_D740(obj, a, b);
    D_00766C90.cnt++;
    return obj;
}
