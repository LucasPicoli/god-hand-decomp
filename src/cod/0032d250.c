#include "godhand/criAix.h"
#include "godhand/criCbTbl.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"
extern void SVM_DelCbSvr(int a0, int a1);
extern void AIXSJD_Finish(void);
extern void ADXT_Finish(void);

__attribute__((section(".text.AIXP_Finish")))
void AIXP_Finish(void)
{
    int i;
    AixpHn *hn;

    if (--D_003D1474 == 0) {
        for (i = 0; i < AIXP_NUM; i++) {
            hn = &D_003D1488[i];
            if (hn->used == 1) {
                AIXP_Destroy(hn);
            }
        }
        func_003A52F0(D_003D1488, 0, sizeof(D_003D1488));
        SVM_DelCbSvr(2, 0);
        SVM_DelCbSvr(5, D_003D1478);
        AIXSJD_Finish();
        ADXT_Finish();
        for (i = 0; i < AIXP_NUM; i++) {
            hn = &D_003D1488[i];
            if (hn->used != 0) {
                SVM_CallErr1(D_004529A0);
                AIXP_Destroy(hn);
            }
        }
    }
}
