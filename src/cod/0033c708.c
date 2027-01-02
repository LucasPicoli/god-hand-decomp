/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

__attribute__((section(".text.GetField_F_33CE80")))
int GetField_F_33CE80(int *a0) { return a0[0xF]; }

__attribute__((section(".text.SetField_4_35FC78")))
void SetField_4_35FC78(int *a0, int a1) { a0[4] = a1; }

__attribute__((section(".text.ReturnK_Neg1_369FB0")))
int ReturnK_Neg1_369FB0(void) { return -1; }

__attribute__((section(".text.func_0033C708")))
void func_0033C708(int a0) { D_003E9D5C = a0; }

__attribute__((section(".text.func_00360710")))
void func_00360710(int a0) { D_003EE804 = a0; }

__attribute__((section(".text.SetField_1_35FC58")))
void SetField_1_35FC58(int *a0, int a1) { a0[1] = a1; }

__attribute__((section(".text.CFT_Init")))
int CFT_Init(void) {
    D_00766CD0 = &D_0045A290;
    return CFTPS2_InitMaxAlpha();
}
