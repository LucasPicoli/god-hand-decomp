/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criFs.h"
#include "godhand/MemFile.h"
#include "godhand/criCbTbl.h"

extern const char D_004551B8[];
extern void mfCiStopTr(void);

__attribute__((section(".text.func_003369D0")))
int func_003369D0(signed char *hn)
{
    if (hn == 0) {
        func_00336330(hn, D_004551B8);
        return 0;
    }
    return hn[1];
}

__attribute__((section(".text.func_00336A08")))
int func_00336A08(int *hn)
{
    if (hn == 0) {
        func_00336330(hn, D_004551D0);
        return 0;
    }
    return hn[1];
}

__attribute__((section(".text.func_00336AC0")))
int func_00336AC0(MemFileReader *hn)
{
    if (hn == 0) {
        func_00336330(hn, D_004551B8);
        return 0;
    }
    return hn->rdBytes;
}

__attribute__((section(".text.func_003367C0")))
int func_003367C0(int *hn)
{
    if (hn == 0) {
        func_00336330(hn, D_00455130);
        return 0;
    }
    return hn[4];
}

__attribute__((section(".text.mfCiClose")))
void mfCiClose(signed char *hn)
{
    if (hn == 0) return;
    mfCiStopTr();
    if (hn[0] == 1) {
        hn[0] = 0;
        Forward3A52F0_336588(hn);
    }
}

__attribute__((section(".text.mfCiSeek")))
int mfCiSeek(MemFileReader *hn, int off, int whence)
{
    int pos, len;
    if (hn == 0) {
        func_00336330(hn, D_00455110);
        return 0;
    }
    Forward33B658_3362E8();
    if (whence == 0) hn->pos = off;
    else if (whence == 2) hn->pos = hn->nsct + off;
    else if (whence == 1) hn->pos = hn->pos + off;
    len = hn->nsct;
    pos = hn->pos;
    if (pos >= len) pos = len;
    if (pos < 0) pos = 0;
    hn->pos = pos;
    Forward33B670_336300();
    return hn->pos;
}
