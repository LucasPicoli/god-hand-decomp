/* cygnus-2.96: SFD_Create, creates a handle in a free slot of D_003EE2C4;
 * reports when every slot is taken. */
#include "godhand/sftim.h"

extern void *D_003EE2C4[8];
extern int sfply_ChkCrePara(int a0);
extern int sfply_SearchFreeHn(void);
__attribute__((section(".text.SFD_Create")))
void *SFD_Create(int a0, int a1)
{
    void **tbl = D_003EE2C4;
    void *hn;
    int i;

    if (sfply_ChkCrePara(a0) != 0)
        return 0;
    i = sfply_SearchFreeHn();
    if (i == -1) {
        SFLIB_SetErr(0, 0xFF000206);
        return 0;
    }
    /* SFD_Create still takes the create record as int (0x358290). */
    hn = sfply_CreateHn((SfdCrePrm *)a0, a1);
    tbl[i] = hn;
    return hn;
}
