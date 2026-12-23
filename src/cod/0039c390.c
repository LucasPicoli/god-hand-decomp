/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

extern int SifGetReg(int reg);
extern void Obj0000_Set_D_003FAE30_Field_10_Zero(void);
extern void sceSifExecNotifyHandler(int a0, int a1);

__attribute__((section(".text.sceSifSyncIop")))
int sceSifSyncIop(void) {
    if (SifGetReg(4) & 0x40000) {
        Obj0000_Set_D_003FAE30_Field_10_Zero();
        sceSifExecNotifyHandler(1, 1);
        sceSifExecNotifyHandler(0, 1);
        return 1;
    }
    return 0;
}

__attribute__((section(".text._sceMpegError")))
void _sceMpegError(void *m, const char *msg) {
    int local[2];
    void *cb = *(void **)((char *)m + 0x868);
    if (cb != 0 && m != 0 && *(int *)((char *)m + 0xC) != 0) {
        local[1] = (int)msg;
        local[0] = 0;
        _sceMpegDispatchMpegCallback(cb, local);
        return;
    }
    func_0039C218(msg);
}
