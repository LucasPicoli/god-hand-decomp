/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/criAix.h"


__attribute__((section(".text.AIXP_GetAdxt")))
AdxPly *AIXP_GetAdxt(AixpHn *hn, int trno) {
    int small = trno <= AIXP_TRNO_MAX;
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452B98);
        return 0;
    }
    if (!small) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452BC0);
        return 0;
    }
    return hn->adxt[trno];
}

__attribute__((section(".text.func_0032E228")))
int func_0032E228(AixpHn *hn) {
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452DB0);
        return -1;
    }
    if (hn->stat >= AIXP_STAT_PREP && hn->stat <= AIXP_STAT_PLAYEND) {
        return func_0032F4C8(hn->dmx);
    }
    return 0;
}

__attribute__((section(".text.func_0032E2B8")))
int func_0032E2B8(AixpHn *hn) {
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452DE8);
        return -1;
    }
    if (hn->stat >= AIXP_STAT_PREP && hn->stat <= AIXP_STAT_PLAYEND) {
        return func_0032F4F0(hn->dmx);
    }
    return 0;
}

__attribute__((section(".text.func_0032E348")))
int func_0032E348(AixpHn *hn) {
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452E20);
        return -1;
    }
    if (hn->stat >= AIXP_STAT_PREP && hn->stat <= AIXP_STAT_PLAYEND) {
        return func_0032F528(hn->dmx);
    }
    return 0;
}

__attribute__((section(".text.SRD_SceClose")))
int SRD_SceClose(int fd) {
    int s0;
    func_00331D40();
    s0 = sceClose(fd);
    if (s0 < 0) {
        func_003B1F28(D_00454150, s0);
    }
    func_00331D78();
    return s0;
}
