#include "godhand/globals.h"
#include "godhand/sfxlib.h"
extern int GetD003EE804_360720(void);

__attribute__((section(".text.sfxzmv_MakeZ16TblFromOrgZ32")))
void sfxzmv_MakeZ16TblFromOrgZ32(void *hn, unsigned int *src, short *dst)
{
    int i;

    if (GetD003EE804_360720() == 1) {
        for (i = 0; i < 0x100; i++)
            dst[i] = src[i] >> 15;
    } else {
        SFXLIB_Error(0, 0, D_0045A0A0);
    }
}
