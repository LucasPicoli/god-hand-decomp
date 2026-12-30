/* cygnus-2.96 matched TU. */
#include "godhand/SndSlot.h"
#include "godhand/seqNode.h"
#include "godhand/mwsfd.h"

__attribute__((section(".text.mwsffrm_CalcFrmCnt")))
int mwsffrm_CalcFrmCnt(int a0, int a1, int a2) {
    return UTY_MulDiv(a0, a1, a2 * 1000);
}

__attribute__((section(".text.SFBUF_SetPrepFlg")))
void SFBUF_SetPrepFlg(SftimHn *a0, int a1, int a2) {
    if (a1 != 8) {
        char *p = (char *)a0 + a1*0x74; /* the cast: a byte offset to the track */
        *(int*)(p + 0x1318) = a2;
    }
}

__attribute__((section(".text.SFBUF_SetTermFlg")))
void SFBUF_SetTermFlg(char *a0, int a1, int a2) {
    if (a1 != 8) {
        char *p = a0 + a1*0x74;
        *(int*)(p + 0x131C) = a2;
    }
}

__attribute__((section(".text.SdeSsqVexeComParaSet")))
void SdeSsqVexeComParaSet(SndSlot *slot, SeqCmd *c) {
    c->plBitFlag = slot->bitFlag;
    c->plSteVol = slot->plSteVol;
    c->plSrdVol = slot->plSrdVol;
    c->plStePan = slot->stePan;
    c->plDopPch = slot->dopPch;
}

__attribute__((section(".text.func_00380870")))
unsigned int func_00380870(unsigned int a0) {
    unsigned int a1 = a0 << 8;
    unsigned int v0 = a0 << 24;
    unsigned int v1 = a0 >> 8;
    a1 = a1 & 0x00FF0000;
    v1 = v1 & 0xFF00;
    v0 = v0 | a1;
    a0 = a0 >> 24;
    v0 = v0 | v1;
    return v0 | a0;
}
