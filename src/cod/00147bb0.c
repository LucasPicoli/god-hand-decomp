#include "godhand/cIDManager.h"
#include "godhand/mtx.h"
extern void Obj0000_Set_D_007474A0_Fields_5D8_5E0(int a);

__attribute__((section(".text.BuildMatrixAndForward_147BB0")))
void BuildMatrixAndForward_147BB0(int a0, int a1, int a2) {
    float buf[16];
    MtxInitRotQuaternion(buf, a2);
    /* casts: this wrapper takes its matrices as ints */
    MtxMultiply((float *)a0, (const float *)a1, buf);
}

__attribute__((section(".text.MtxMulScaleVec")))
void MtxMulScaleVec(int a0, int a1, int a2) {
    float buf[16];
    MtxInitScaleVec(buf, a2);
    /* casts: this wrapper takes its matrices as ints */
    MtxMultiply((float *)a0, (const float *)a1, buf);
}

__attribute__((section(".text.ResetObjFields4C48_161780")))
void ResetObjFields4C48_161780(int a0) {
    cIDManager *mgr;
    Obj0000_Set_D_007474A0_Fields_5D8_5E0(a0);
    cIDBase_release(a0);
    mgr = *D_003C2384;
    mgr->pair[9].tex = 0;
    mgr->pair[9].data = 0;
    func_00161590(a0);
}

__attribute__((section(".text.ResetObjFields3430_161CC0")))
void ResetObjFields3430_161CC0(int a0) {
    cIDManager *mgr;
    Obj0000_Set_D_007474A0_Fields_5D8_5E0(a0);
    cIDBase_release(a0);
    mgr = *D_003C2384;
    mgr->pair[6].tex = 0;
    mgr->pair[6].data = 0;
    func_00161590(a0);
}

__attribute__((section(".text.ResetObjFields9820_1632A0")))
void ResetObjFields9820_1632A0(int a0) {
    cIDManager *mgr;
    Obj0000_Set_D_007474A0_Fields_5D8_5E0(a0);
    cIDBase_release(a0);
    mgr = *D_003C2384;
    mgr->pair[4].tex = 0;
    mgr->pair[4].data = 0;
    func_00161590(a0);
}
