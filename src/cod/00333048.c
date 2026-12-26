#include "godhand/globals.h"
typedef struct {
    char pad0[2];
    char state;
    char pad3[0x14 - 3];
    int unk14;
    char pad18[4];
    void *unk1C;
} CdStreamCtl;

extern char D_00454458[];
extern void func_00332808(CdStreamCtl *, char *);
extern int SRD_Break(void *);
extern void CdSrd_finishRead(void);
extern void dvCiExecServer(void);
extern int func_00333130(CdStreamCtl *);
extern void ADXPS2_PrintfErr(char *);

__attribute__((section(".text.dvCiStopTr")))
void dvCiStopTr(CdStreamCtl *o)
{
    int n;

    n = 0;
    if (o == 0) {
        func_00332808(o, D_00454458);
        return;
    }
    if ((unsigned char)o->state < 2) {
        return;
    }
    if (o->unk1C != 0) {
        SRD_Break(o->unk1C);
    }
    for (;;) {
        CdSrd_finishRead();
        dvCiExecServer();
        func_00333130(o);
        if (o->state != 2) {
            break;
        }
        n++;
        if (n > 0x9FFFF) {
            ADXPS2_PrintfErr(D_004544B8);
            break;
        }
    }
    o->state = 0;
    o->unk14 = 0;
}
