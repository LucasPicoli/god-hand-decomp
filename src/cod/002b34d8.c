/* sn-2.95.3-136 matched TU. */

#include "godhand/cMessage.h"

extern int cMessageWin_takeCode(void *);

extern int ScrElem_selectModeByState(void *);

extern int BgmObj_startEventAndArmTimer(void *);






extern int CutCmd_isInRange(void *);
extern int Obj2B28_ReturnZero_F68(void *);
extern int Obj2B28_ReturnZero_F70(void *);
extern int Obj2B28_ReturnZero_F78(void *);
extern int Obj2B28_ReturnZero_FA8(void *);
extern int Obj2B28_ReturnZero_FD0(void *);
extern int Obj2B28_CopyU16_8C2_To38_ReturnZero(void *);
extern int Obj2B28_ReturnZero_FF0(void *);
extern int Obj2B28_ReturnZero_FF8(void *);

/* Run the handler for the current command's opcode and return its status. */
__attribute__((section(".text.ScrCmdObj_dispatchOpcode")))
int ScrCmdObj_dispatchOpcode(cMessageWin *self) {
    switch (self->cmd->code & MESS_CODE_KIND_MASK) {
    default:     return 0;
    case 0x8000: return func_002B3B70(self);
    case 0x8100: return func_002B3B70(self);
    case 0x8200: return func_002B3B70(self);
    case 0x8300: return func_002B3B70(self);
    case 0x8500: return func_002B3B70(self);
    case 0xA600: return func_002B3B70(self);
    case 0xA700: return func_002B3B70(self);
    case 0x8900: return func_002B3B70(self);
    case 0x9000: return func_002B3B70(self);
    case 0xE700: return func_002B3B70(self);
    case 0xA100: return cMessageWin_takeCode(self);
    case 0xA200: return func_002B2F38(self);
    case 0xA300: return ScrElem_selectModeByState(self);
    case 0xA400:
    case 0xA900: return 0;
    case 0xAA00: return 1;
    case 0xAB00: return func_002B3BE0(self);
    case 0xA500: return func_002B3B70(self);
    case 0xD000: return func_002B39B0(self);
    case 0xE100: return Obj2B28_ReturnZero_F68(self);
    case 0xE000: return Obj2B28_ReturnZero_F70(self);
    case 0xE200: return Obj2B28_ReturnZero_F78(self);
    case 0xE400: return func_002B3B70(self);
    case 0xE500: return func_002B3B70(self);
    case 0xA800: return func_002B3B40(self);
    case 0xD100: return func_002B3C20(self);
    case 0xD300: return func_002B2F80(self);
    case 0xD400: return BgmObj_startEventAndArmTimer(self);
    case 0x8800: return Obj2B28_ReturnZero_FA8(self);
    case 0x8B00: return func_002B2FB0(self);
    case 0xD500: return Obj2B28_ReturnZero_FD0(self);
    case 0xAC00: return Obj2B28_CopyU16_8C2_To38_ReturnZero(self);
    case 0xD600: return Obj2B28_ReturnZero_FF0(self);
    case 0xD700: return Obj2B28_ReturnZero_FF8(self);
    case 0xD800: return func_002B3000(self);
    case 0x8C00: return func_002B3008(self);
    case 0x8E00: return func_002B3020(self);
    case 0x8F00: return func_002B3038(self);
    case 0xDA00: return func_002B3050(self);
    case 0xE800: return CutCmd_isInRange(self);
    }
}
