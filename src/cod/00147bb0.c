#include "godhand/cIDManager.h"
#include "godhand/mtx.h"
extern void Obj0000_Set_D_007474A0_Fields_5D8_5E0(int a);

__attribute__((section(".text.BuildMatrixAndForward_147BB0")))
void BuildMatrixAndForward_147BB0(void *dst, const void *src, const float *q) {
    float buf[16];
    MtxInitRotQuaternion(buf, q);
    MtxMultiply(dst, src, buf);
}

__attribute__((section(".text.MtxMulScaleVec")))
void MtxMulScaleVec(void *dst, const void *src, const void *scale) {
    float buf[16];
    MtxInitScaleVec(buf, scale);
    MtxMultiply(dst, src, buf);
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
