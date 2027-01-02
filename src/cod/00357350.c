/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern void func_00357468(void *a0);

/* matched TU. */










__attribute__((section(".text.sfply_ExecOne")))
void sfply_ExecOne(void *a0) {
    char *s1 = (char *)a0;
    int state = *(int *)(s1 + 0x48);
    long long t2;
    if ((unsigned)(state - 1) >= 4) return;
    if (*(int *)(s1 + 0x44) == 0) return;
    *(volatile int *)(s1 + 0x44) = 0;
    t2 = func_0035BA58();
    if ((unsigned)(state - 2) < 3) func_00357468(s1);
    state = *(int *)(s1 + 0x48);
    switch (state) {
    case 0: break;
    case 1: state = sfply_StatStop(s1); break;
    case 2: state = sfply_StatPrep(s1); break;
    case 3: state = sfply_StatStby(s1); break;
    case 4: state = sfply_StatPlay(s1); break;
    case 5: break;
    case 6: state = func_00357980(s1); break;
    }
    *(int *)(s1 + 0x48) = state;
    /* cast: the SfdPrf there is not a named member of SftimHn yet */
    SFTMR_AddTsum((SfdPrf *)(s1 + 0x3760), func_0035BA58() - t2);
}
