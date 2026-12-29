/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

extern void __do_global_ctors(void);
extern void _IO_free_backup_area(int);
extern void _sceMpegWaitIpuIdle(void *);

__attribute__((section(".text.__main")))
void __main(void) {
    if (D_00755BC8 == 0) {
        D_00755BC8 = 1;
        __do_global_ctors();
    }
}

__attribute__((section(".text.func_0038D140")))
void func_0038D140(int a0) {
    if (*(int *)((char *)a0 + 0x30) != 0) {
        *(int *)((char *)a0 + 0x30) = 0;
    }
    if (*(int *)((char *)a0 + 0x24) != 0) {
        _IO_free_backup_area(a0);
    }
}

__attribute__((section(".text.func_003A0DE8")))
void func_003A0DE8(void *dec) {
    if ((*(volatile unsigned int *)0x10002010 & 0x80004000) == 0x80000000) {
        _sceMpegWaitIpuIdle(dec);
    }
}
