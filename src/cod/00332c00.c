/* cygnus-2.96: open a file handle on dev: look the file up, read its size from the disc when unknown,
 * and reset the read state. */
#include "godhand/globals.h"
#include "godhand/criFs.h"
#include "godhand/iopReq.h"
#include "godhand/criStm.h"
#define SECTOR_SHIFT  11
#define SECTOR_MASK   0x7FF

extern void func_00332808(void *dev, char *msg);
extern DvCiHn *dvci_alloc(void);
extern int dvci_get_fstate(void *dev, sceCdlFILE *info);
extern void dvci_conv_fname(void *dev, char *name);
extern int sceCdSync(int mode);
extern int dvCiCdSearchFile(sceCdlFILE *info, char *name);

__attribute__((section(".text.dvCiOpen")))
DvCiHn *dvCiOpen(void *dev, void *arg, int mode)
{
    DvCiHn *f;
    int kind;
    unsigned int size;

    if (dev == 0) {
        func_00332808(dev, D_00454380);
        return 0;
    }
    if (mode != 0) {
        func_00332808(0, D_004543A8);
        return 0;
    }
    f = dvci_alloc();
    if (f == 0) {
        func_00332808(0, D_004543D0);
        return 0;
    }
    kind = dvci_get_fstate(dev, &f->file);
    if (f->file.size == 0) {
        dvci_conv_fname(dev, D_003D9C90);
        ADXPS2_PrintfErr(D_00454400, D_003D9C90);
        SRD_SetHistory(0x8300);
        sceCdSync(0);
        SRD_SetHistory(0x8301);
        if (dvCiCdSearchFile(&f->file, D_003D9C90) == 0) {
            func_00332808(0, D_00454428);
            Forward3A52F0_332BE0(f);
            return 0;
        }
        f->sized = 0;
    } else {
        f->sized = 1;
    }
    size = f->file.size;
    f->fsct = (size + SECTOR_MASK) >> SECTOR_SHIFT;
    f->used = 1;
    f->fsize = size;
    f->ofs = 0;
    f->buf = 0;
    f->rqsct = 0;
    f->rdsct = 0;
    f->stat = 0;
    f->req = 0;
    if (kind == 1)
        f->fsct = 0x7FFFFFFF;
    return f;
}
