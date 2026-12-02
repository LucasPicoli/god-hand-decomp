/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"

__attribute__((section(".text.cCoreSave_setGold")))
void cCoreSave_setGold(cCoreSave *self, int gold) {
    cCoreSaveData *data = self->data;
    if (data) data->gold = gold;
}

__attribute__((section(".text.cCoreSave_SetOliviaCostumeNo")))
void cCoreSave_SetOliviaCostumeNo(cCoreSave *self, int no) {
    cCoreSaveData *data = self->data;
    if (data) data->oliviaCostumeNo = no;
}

__attribute__((section(".text.cPadVib_stopSeq")))
void cPadVib_stopSeq(char *a0) {
    *(int *)(a0 + 0x4) = 0;
}

__attribute__((section(".text.cRoomJump_setTblAddr")))
void cRoomJump_setTblAddr(int *arg0, int arg1) { *((int *)((char *)arg0 + 0x0)) = arg1; }

__attribute__((section(".text.cSnd_SetBgmState")))
void cSnd_SetBgmState(cSnd *self, int state) { self->bgmState = state; }
