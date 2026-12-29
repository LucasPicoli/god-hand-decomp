/* cygnus-2.96: open a file handle on dev: look the file up, open it, read its size when unknown, and
 * reset the read state. */
#include "godhand/criFs.h"
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#define SECTOR_SHIFT  11
#define SECTOR_MASK   0x7FF

typedef struct HostFileInfo {
    int fd;                             /* 0x00 */
    int size;                           /* 0x04 */
} HostFileInfo;

typedef union HostFileStat {
    long all;
    HostFileInfo f;
    int words[2];                       /* f as the two ints htci_get_finf stores */
} HostFileStat;

extern void func_00334008(void *dev, char *msg);
extern HtCiHn *htci_alloc(void);
extern void ADXPS2_PrintfWarn(char *fmt, ...);

__attribute__((section(".text.htCiOpen")))
HtCiHn *htCiOpen(void *dev, void *arg, int mode)
{
    HtCiHn *f;
    HostFileStat info;

    info.all = 0;
    if (dev == 0) {
        func_00334008(dev, D_00454878);
        return 0;
    }
    if (mode != 0) {
        func_00334008(0, D_004548A0);
        return 0;
    }
    f = htci_alloc();
    if (f == 0) {
        func_00334008(0, D_004548C8);
        return 0;
    }
    htci_get_finf(dev, info.words);
    if (info.f.size == 0) {
        htci_conv_fname(dev, D_003DA250);
        ADXPS2_PrintfWarn(D_004548F8, dev);
        f->fsize = htCiGetFileSize64(dev);
        if (f->fsize == 0)
            return 0;
        SRD_SetHistory(0x4900);
        f->fd = SRD_SceOpen(D_003DA250, D_003DA390);
        SRD_SetHistory(0x4901);
        if (f->fd < 0) {
            func_00334008(0, D_00454920);
            Forward3A52F0_334500(f);
            return 0;
        }
        f->sized = 0;
    } else {
        f->sized = 1;
        f->fd = info.f.fd;
        f->fsize = info.f.size;
    }
    f->ofs = 0;
    f->buf = 0;
    f->rqsct = 0;
    f->fsct = (f->fsize + SECTOR_MASK) >> SECTOR_SHIFT;
    f->unk14 = 0;
    f->stat = 0;
    f->used = 1;
    return f;
}
