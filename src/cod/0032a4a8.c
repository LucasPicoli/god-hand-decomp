/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"
#include "godhand/criStm.h"
#include "godhand/globals.h"
#include "godhand/iopReq.h"

extern void NoOp_33E6A8(void);
extern void NoOp_33E6B0(void);

__attribute__((section(".text.func_0032A4A8")))
void *func_0032A4A8(void *a0) {
    void *ret;
    NoOp_33E6A8();
    ret = func_0032A4E0(a0);
    NoOp_33E6B0();
    return ret;
}

__attribute__((section(".text.func_00334008")))
void func_00334008(void *a0, void *a1) {
    void (*fn)(void *, void *, void *) = (void *)(long)D_003D9F6C;
    if (fn != 0) {
        fn((void *)(long)D_003D9F70, a1, a0);
    }
}

extern char D_00454708[];
extern char D_00454738[];
extern char D_00454758[];
extern char D_00454780[];
extern char D_004547B8[];
extern char D_004547E0[];
extern char D_00454818[];
extern char D_00454848[];

/* The size of the file `name`: the one in the file list when that isn't 0, else found by opening it
 * and seeking to its end. 0 after an error, which is reported; after a seek error the file is
 * closed first. */
__attribute__((section(".text.htCiGetFileSize64")))
long htCiGetFileSize64(char *name)
{
    int info[2];                    /* htci_get_finf: descriptor, size */
    int r;
    int fd;
    long size;
    if (name == 0) {
        func_00334008(0, D_00454708);
        return 0;
    }
    htci_get_finf(name, info);
    if (info[1] == 0) {
        htci_conv_fname(name, D_003DA250);
        SRD_SetHistory(0x4400);
        fd = SRD_SceOpen(D_003DA250, 1);
        SRD_SetHistory(0x4401);
        if (fd < 0) {
            ADXPS2_PrintfErr(D_00454738, D_003DA250);
            func_00334008(0, D_00454758);
            return 0;
        }
        if (fd == 0x10004) {
            ADXPS2_PrintfErr(D_00454780);
            func_00334008(0, D_004547B8);
            return 0;
        }
        if (fd == 0x13) {
            ADXPS2_PrintfErr(D_004547E0);
            func_00334008(0, D_004547B8);
            return 0;
        }
        SRD_SetHistory(0x4600);
        func_00331DB8(fd, 0, 0);
        SRD_SetHistory(0x4601);
        SRD_SetHistory(0x4600);
        size = func_00331DB8(fd, 0, 2);
        SRD_SetHistory(0x4601);
        if (size < 0) {
            func_00334008(0, D_00454818);
            SRD_SetHistory(0x4500);
            SRD_SceClose(fd);
            SRD_SetHistory(0x4501);
            return 0;
        }
        SRD_SetHistory(0x5000);
        r = SRD_SceClose(fd);
        SRD_SetHistory(0x5001);
        if (r < 0) {
            func_00334008(0, D_00454848);
            return 0;
        }
    } else
        /* retail loads info[1] twice (0x334340, 0x334348) */
        size = info[1];
    return size;
}
