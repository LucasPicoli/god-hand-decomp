/* cygnus-2.96: stream frame step: advance the current frame (by callback or by one), wrap at the loop
 * end, and when looping reprogram the reader range for the new frame. */
#include "godhand/criAix.h"

extern void func_003281C8(ADXStm *stm);
extern void Obj33F8_Tramp_0033B658_FC70(void);
extern void Obj33F8_Tramp_0033B670_FC88(void);

__attribute__((section(".text.aixp_entry_eos_cb")))
void aixp_entry_eos_cb(AixpHn *hn)
{
    int frame;
    int kind;
    int ofs;
    int len;

    if (hn->unk1AC != 1 && hn->stat != 2)
        return;
    if (hn->nextFn != 0) {
        hn->unk1BC = hn->nextFn(hn->nextObj, hn->unk1BC, func_0032F4F0(hn->dmx) - 1);
        if (hn->unk1BC < 0) {
            hn->unk1B0 = 0;
            hn->unk1B1 = 0;
        }
    } else {
        hn->unk1BC++;
    }
    if (hn->unk1B0 == 1 && hn->unk1BC >= hn->loopEnd)
        hn->unk1BC = hn->loopStart;
    if (hn->unk1B1 != 1)
        return;
    if (hn->unk1BC >= func_0032F4F0(hn->dmx))
        return;
    Obj33F8_Tramp_0033B658_FC70();
    frame = hn->unk1BC;
    kind = func_0032F570(hn->dmx);
    switch (kind) {
    case 0:
        AIXSJD_GetPhMediaInf(hn->dmx, frame, &ofs, &len);
        func_003280D8(hn->stm, ofs / 2048);
        ADXSTM_SetEos(hn->stm, (ofs + len) / 2048);
        func_003281C8(hn->stm);
        break;
    case 1:
        func_003280D8(hn->stm, 0);
        ADXSTM_SetEos(hn->stm, -1);
        func_003281C8(hn->stm);
        break;
    }
    Obj33F8_Tramp_0033B670_FC88();
}
