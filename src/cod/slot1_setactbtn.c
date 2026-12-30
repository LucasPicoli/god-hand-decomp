/* Slot1_SetActBtn — register the action-button handler ActBtnHandler_Variant1 for slot 1
 * (table D_00568288, fields 4/0x15) with the object a0, via
 * cActionButton_set.  sn-2.95.3-136. */
#include "godhand/cActionButton.h"

extern void ActBtnHandler_Variant1(void);

__attribute__((section(".text.Slot1_SetActBtn")))
void Slot1_SetActBtn(void *a0) {
    /* (int): cActionButton_set takes it as an int */
    cActionButton_set(&D_00568288, 4, 0x15, 0, (void *)&ActBtnHandler_Variant1, (int)a0, 0);
}
