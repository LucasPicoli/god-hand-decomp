#include "godhand/sftim.h"
#include "godhand/globals.h"
#include "godhand/mwsfd.h"
extern int MWSFD_GetUsePicUsr(void);
extern int SUD_AnalyTypeDivField(void *usr, int size);

__attribute__((section(".text.func_00344C98")))
int func_00344C98(void *sfd, SfdFrmInf *inf, void *usr, int size)
{
    int mode = 0;
    int use;
    unsigned int picstr;

    picstr = inf->tail.picStruct;
    if (picstr < 3) {
        if (picstr == 0)
            goto error;
    } else if (picstr == 3) {
        if (inf->tail.progressive != 0)
            goto done;
    } else {
        goto error;
    }
    mode = 2;
    goto done;
error:
    MWSFSVM_Error(D_004578B8);
done:
    use = MWSFD_GetUsePicUsr();
    if (use == 1) {
        if (SUD_AnalyTypeDivField(usr, size) == use)
            mode = 2;
    }
    return mode;
}
