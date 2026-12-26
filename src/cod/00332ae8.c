#include "godhand/criFs.h"
#include "godhand/globals.h"
extern int dvci_get_fstate(char *name, CriFileStat *info);
extern int dvci_conv_fname(char *name, char *dir);
extern void SRD_SetHistory(int id);
extern int sceCdSync(int a);
extern int dvCiCdSearchFile(CriFileStat *info, char *dir);
extern void ADXPS2_PrintfErr(char *fmt, char *dir);
extern void func_00332808(void *obj, char *msg);

__attribute__((section(".text.dvCiGetFileSize")))
int dvCiGetFileSize(char *name)
{
    CriFileStat info;

    if (name == 0) {
        func_00332808(name, D_004542F8);
        return 0;
    }
    dvci_get_fstate(name, &info);
    if (info.found == 0) {
        dvci_conv_fname(name, D_003D9C90);
        SRD_SetHistory(0x8200);
        sceCdSync(0);
        SRD_SetHistory(0x8201);
        if (dvCiCdSearchFile(&info, D_003D9C90) == 0) {
            ADXPS2_PrintfErr(D_00454328, D_003D9C90);
            func_00332808(0, D_00454350);
            return 0;
        }
    }
    return info.found;
}
