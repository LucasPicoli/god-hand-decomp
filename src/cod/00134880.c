/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/motion.h"
#include "godhand/BlackJack.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"

extern void func_002A84A8(void *a0, int a1, int a2, int a3, float f12);
extern int setMotionInfo(void *a0, int a1, int a2, int a3, float f12, float f13, int t0);
extern void func_002B6400(int a0);
extern void CustomIDWork_SetNumber(void *self, int number);
extern int SetField214PtrThenInit_1B6F38(void *obj);
extern char *InitFields_1B6E90(char *a0);
extern int func_00305908(void *self, int id, void *data);
extern void cActionButton_set(void *a0, int a1, int a2, int a3, int a4, int a5, int a6);
extern char D_00568288;
extern void MtxMultiply(int a0, int a1, void *a2);

__attribute__((section(".text.func_002A8578")))
void func_002A8578(void *obj, int motA, int motB, int mode, float start, int sel, int keep) {
    int m = sel & 0xFFFF;
    if ((keep & 0xFFFF) == 0) {
        func_002A84A8(obj, motA, motB, mode, start);
    }
    setMotionInfo(obj, motA, motB, mode,
                  *(float*)((char*)obj + 0x5A8), start, m);
}

__attribute__((section(".text.cNode_setLocalTranslation")))
void cNode_setLocalTranslation(int a0, int a1)
{
    char *d;
    func_002B6400(a0);
    d = (char*)a0 + 0x40;
    if (d != (char*)a1) {
        *(float*)((char*)a0 + 0x40) = *(float*)((char*)a1 + 0x0);
        *(float*)(d + 0x4) = *(float*)((char*)a1 + 0x4);
        *(float*)(d + 0x8) = *(float*)((char*)a1 + 0x8);
    }
}

__attribute__((section(".text.cCollisionSolidManage_CreateSphere")))
void cCollisionSolidManage_CreateSphere(cCollisionSolidManage *self, struct cGameObj *owner,
                                        const struct cMatrix *body, const cVec *center, float radius) {
    cCollisionSolidManageUnit *unit = func_001346C8(self, owner);
    if (unit) {
        func_00134520(unit, body, center, radius);
    }
}

__attribute__((section(".text.CustomIDWork_SetNumber_1D5760")))
void CustomIDWork_SetNumber_1D5760(BlackJack *self, int number) {
    CustomIDWork_SetNumber(&self->elem[BLACKJACK_ELEM_NUMBER], number);
}

__attribute__((section(".text.cFILTER_gif_tag_start")))
void cFILTER_gif_tag_start(int a0, int a1, long a2) {
    int *p = (int *)(a0 + 0x10000);
    int v1 = p[0];
    *(short *)((char *)p + 0x14) = (short)(a1 & 0xFF);
    p[1] = v1;
    p[0] = v1 + 0x10;
    *(long *)((char *)p + 8) = a2;
    *(int *)((char *)p + 0x10) = 0;
}

__attribute__((section(".text.cFILTER_gif_tag_end")))
void cFILTER_gif_tag_end(int a0) {
    char *base = (char *)(a0 + 0x10000);
    unsigned long v1 = *(unsigned short *)(base + 0x14);
    unsigned long v0 = *(unsigned int *)(base + 0x10);
    long *p = *(long **)(base + 4);
    v0 = v0 | (v1 << 15);
    v0 = v0 | ((unsigned long)0x8000 << 45);
    *p = v0;
    *(long *)((char *)(*(long **)(base + 4)) + 8) = *(long *)(base + 8);
}

__attribute__((section(".text.cNode_setLocalScale")))
void cNode_setLocalScale(int a0, int a1)
{
    char *d;
    func_002B6400(a0);
    d = (char*)a0 + 0x20;
    if (d != (char*)a1) {
        *(float*)((char*)a0 + 0x20) = *(float*)((char*)a1 + 0x0);
        *(float*)(d + 0x4) = *(float*)((char*)a1 + 0x4);
        *(float*)(d + 0x8) = *(float*)((char*)a1 + 0x8);
    }
}

__attribute__((section(".text.func_001C7DE0")))
int func_001C7DE0(void *a0) {
    *(int **)((char *)a0 + 0x214) = &D_00429DD8;
    return SetField214PtrThenInit_1B6F38(a0);
}

#include "godhand/vu0.h"




__attribute__((section(".text.func_001C7D98")))
char *func_001C7D98(char *a0) {
    InitFields_1B6E90(a0);
    *(int*)(a0 + 0x214) = (int)&D_00429DD8;
    VU0_SQC2_VF0(a0, 0x610);
    VU0_SQC2_VF0(a0, 0x630);
    *(int*)(a0 + 0x5B0) |= 0x8;
    return a0;
}

__attribute__((section(".text.espSys_effDataRegist")))
void espSys_effDataRegist(void *self, int id, void *data) {
    func_00305908(self, id, data);
}

__attribute__((section(".text.func_002DB770")))
void func_002DB770(void)
{
    cActionButton_set(&D_00568288, 0xB, 0x13, 0x10, 0, 0, 0);
}

__attribute__((section(".text.MtxMulRotVec")))
void MtxMulRotVec(int a0, int a1, int a2, int a3)
{
    float buf[16];
    /* (const cVec *): this wrapper still takes its rotation as an int. */
    MtxInitRotVec(buf, (const cVec *)a2, a3 & 0xFF);
    MtxMultiply(a0, a1, buf);
}
