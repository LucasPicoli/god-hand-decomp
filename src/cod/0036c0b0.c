#include "godhand/globals.h"
#include "godhand/sfdSys.h"
#include "godhand/MpvHandle.h"
extern MpvLibWork D_00766CE8;
extern void func_0036C438(int pool, int size);
extern void UTY_MemcpyDword(MpvLibWork *mgr, char *name, unsigned int n);

__attribute__((section(".text.mpvlib_InitWork")))
void mpvlib_InitWork(int num, int addr)
{
    int work = (addr + 0x3F) & ~0x3F;
    int chbuf;
    int pool;

    /* (void *): work holds the address as an int */
    UTY_MemsetDword((void *)work, 0, (num * 0x118) + 0x800);
    chbuf = work + num * 0x440;
    pool = chbuf + 0x420;
    func_0036C438(pool, 0x1BE0);
    UTY_MemcpyDword(&D_00766CE8, D_0045A420, 0x10);
    D_00766CE8.chbuf = chbuf;
    D_00766CE8.pool = pool;
    D_00766CE8.num = num;
    D_00766CE8.work = (char *)work;    /* cast: work holds the address as an int */
}
