#include "godhand/cCoreSave.h"
#include "godhand/cModel.h"
__attribute__((section(".text.ClearFields00And30_1EE768")))
int ClearFields00And30_1EE768(int a0) {
    *(int*)((char*)a0 + 0x30) = 0;
    *(int*)((char*)a0 + 0x0) = 0;
    return a0;
}

__attribute__((section(".text.ClearField00_1F6CE0")))
int ClearField00_1F6CE0(int a0) {
    *(int*)((char*)a0 + 0x0) = 0;
    return a0;
}

__attribute__((section(".text.cBoundingBox")))
cBox *cBoundingBox(cBox *box) {
    box->center[0] = 0.0f;
    box->center[1] = 0.0f;
    box->center[2] = 0.0f;
    box->half[0] = 0.0f;
    box->half[1] = 0.0f;
    box->half[2] = 0.0f;
    return box;
}

__attribute__((section(".text.cCoreSave_getBlock180")))
/* Address of the 0x180 block, or 0 without a record. */
int cCoreSave_getBlock180(cCoreSave *self) {
    cCoreSaveData *data = self->data;
    if (data == 0) {
        return 0;
    }
    return (int)data->unk180;
}

__attribute__((section(".text.cCoreSave_setLevelPoint")))
/* Set the level points. */
void cCoreSave_setLevelPoint(cCoreSave *self, short points)
{
    cCoreSaveData *data = self->data;
    if (data != 0) data->levelPoint = points;
}

__attribute__((section(".text.cCoreSave_getAddGold")))
/* Recent gold pickup `i`, 0 without a record. */
int cCoreSave_getAddGold(cCoreSave *self, int i)
{
    cCoreSaveData *data = self->data;
    if (data == 0) return 0;
    return data->addGold[i];
}

__attribute__((section(".text.cCoreSave_getStock")))
/* Stock count `i`, 0 without a record. */
unsigned char cCoreSave_getStock(cCoreSave *self, int i)
{
    cCoreSaveData *data = self->data;
    if (data == 0) return 0;
    return data->stock[i];
}
