/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/cGameObj.h"
#include "godhand/rand.h"
#include "godhand/cGameObjFn.h"
#include "godhand/pl00Fn.h"
#include "godhand/pl00Step.h"
#include "godhand/cEmManage.h"

extern void SetBytes2F4Mode10_2833C0(void *a0, int a1);
extern void Obj0000_Clear_Fields_640_648_124E58(void *a0);

__attribute__((section(".text.func_0025B5A8")))
void func_0025B5A8(void *a0){ char *s0=(char*)a0;
 switch(*(unsigned char*)(s0+0x2F6)){
 case 0: {
  int nb=Obj0000_Get_Byte_17C3_NZ_2_276468(s0)&0xFFFF;
  int f=irand()&1; int s2, s1;
  *(unsigned char*)(s0+0x2F7)=f;
  if(*(unsigned char*)(s0+0x2F7)){ int b=*(int*)(s0+0x304); s2=*(int*)(b+0x3DF4)+b; s1=*(int*)(b+0x3DF8)+b; }
  else { int b=*(int*)(s0+0x304); s2=*(int*)(b+0x3DEC)+b; s1=*(int*)(b+0x3DF0)+b; }
  *(int*)(s0+0x16D0)=*(int*)(s0+0x16D0)&0xFEFFFFFF;
  func_002A8578(s0,s2,s1,2,0.0f,nb,0);
  if(*(int*)(s0+0x748)) Obj2810_SetState_D_a1(*(void**)(s0+0x748),*(unsigned char*)(s0+0x2F7));
  if(*(int*)(s0+0x74C)) SetBytes2F4Mode10_2833C0(*(void**)(s0+0x74C),*(unsigned char*)(s0+0x2F7));
  if(*(int*)(s0+0x750)) SetBytes2F4Mode10_2833C0(*(void**)(s0+0x750),*(unsigned char*)(s0+0x2F7));
  *(unsigned char*)(s0+0x2F6)=*(unsigned char*)(s0+0x2F6)+1; }
 case 1:
  if(moveMotion(s0)!=0){ func_0026F120(a0);
   if(func_0026F1D8(s0)!=0) func_00270C78(a0); else func_002705D8(s0); }
  break; } }

__attribute__((section(".text.func_0027C2B8")))
void func_0027C2B8(cEm00 *self)
{
    char *v0;
    float f;

    self->unk1560 |= 3;
    switch (self->step) {
    case 0:
        self->stepArg = irand() & 1;
        if (self->stepArg) {
            v0 = self->pack;
            func_002A8578(self, *(int *)(v0 + 0x18) + (int)v0, *(int *)(v0 + 0x1C) + (int)v0,
                          5, 0.0f, 0, 0);
            InitRenderStruct_2A8608((cGameObj *)self, 0xBC, 0x1E, 0, 2, self->heldObj);
        } else {
            v0 = self->pack;
            func_002A8578(self, *(int *)(v0 + 0x20) + (int)v0, *(int *)(v0 + 0x24) + (int)v0,
                          5, 0.0f, 0, 0);
            InitRenderStruct_2A8608((cGameObj *)self, 0xBC, 0x1F, 0, 2, self->heldObj);
        }
        self->timerA = 1;
        self->timer = 0.0f;
        self->step = self->step + 1;
        /* fallthrough */
    case 1:
        if (moveMotion(self) != 0) {
            self->mode = 0;
            self->phase = 0;
            self->step = 0;
            self->stepArg = 0;
        }
    }
    if (self->seqFlags & 1) {
        if (self->stepArg) {
            f = self->timer - self->speedRate;
            self->timer = f;
            if (f <= 0.0f) {
                self->timer = 6.0f;
                cEm00_throwHeld(self, self->stepArg, 0);
            }
        } else if (self->timerA != 0) {
            self->timerA = 0;
            cEm00_throwHeld(self, self->stepArg, 0);
        }
    } else {
        self->timerA = 1;
    }
}

static __inline__ long inr(unsigned short k, int lo, int hi)
{
    long c; int t;
    c = 0;
    if (k >= lo) { t = (k < hi); c = t; }
    return c;
}
__attribute__((section(".text.func_0010F4B8")))
void func_0010F4B8(void *a0)
{
    cGameObj *s0 = a0;
    switch (s0->step) {
    case 0: {
        int p1, p2;
        *(short *)((char *)s0 + 0x5E0) = 0;
        *(short *)((char *)s0 + 0x5E2) = 0;
        pl00_catchTarget(s0, 0);
        if (*(int *)((char *)s0 + 0x640) != 0) {
            if (inr(*(unsigned short *)(*(int *)((char *)s0 + 0x640) + 0x2FE), 0x200, 0x300) & 0xFF)
                cCoreSave_addGameLevelPoint(&D_00569B70, 0x14);
        }
        if (s0->stepArg != 0) {
            char *v;
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(a0, (int)(*(float *)((char *)s0 + 0x600) * 20.0f), 0x19, 0xB, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, (int)(*(float *)((char *)s0 + 0x600) * 20.0f), 0x19, 0xB, 0, 0x123);
            *(char *)((char *)s0 + 0x1684) = 0;
            v = s0->pack;
            p1 = *(int *)(v + 0x1C8) + (int)v;
            p2 = *(int *)(v + 0x1CC) + (int)v;
        } else {
            char *v;
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(a0, (int)(*(float *)((char *)s0 + 0x600) * 20.0f), 0x18, 0x1D, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, (int)(*(float *)((char *)s0 + 0x600) * 20.0f), 0x18, 0x1D, 0, 0x123);
            *(char *)((char *)s0 + 0x1684) = 0;
            v = s0->pack;
            p1 = *(int *)(v + 0x1A4) + (int)v;
            p2 = *(int *)(v + 0x1A8) + (int)v;
        }
        func_002A8578(s0, p1, p2, 3, 0.0f, 0, 0);
        s0->hitFlash = 15.0f;
        s0->step += 1;
    }
    case 1:
        func_00124EC0(s0);
        if (*(int *)((char *)s0 + 0x640) != 0)
            *(char *)((char *)s0 + 0x648) = 0x14;
        if (moveMotion(s0) != 0) {
            if (s0->stepArg == 0)
                Obj0000_Clear_Fields_640_648_124E58(s0);
            pl00_clearMotionCam(s0, 1, 0);
            *(char *)((char *)s0 + 0x2F4) = 0;
            *(char *)((char *)s0 + 0x2F5) = 0;
            *(char *)((char *)s0 + 0x2F6) = 0;
            *(char *)((char *)s0 + 0x2F7) = 0;
        }
        break;
    }
    /* (pl00 *): s0 is the player, held here as a cGameObj */
    func_0010A438((pl00 *)s0);
    if (s0->seqFlags & 0x100) {
        cEmManage_SetSpeedRate(&D_005864F0, 0.1f);
    }
    if (func_00123938(s0, 1) != 0) {
        if (s0->stepArg == 0)
            Obj0000_Clear_Fields_640_648_124E58(s0);
        pl00_clearMotionCam(s0, 1, 0);
    }
}

__attribute__((section(".text.func_00287E50")))
void func_00287E50(void *a0)
{
    cGameObj *s0 = a0;
    s0->hitFlash = 3.0f;
    *(int *)((char *)s0 + 0x15B0) = *(int *)((char *)s0 + 0x15B0) | 0x10000;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s0, 0);
    s0->unk258 = s0->unk258 | 0x80000000;
    switch (s0->step) {
    case 0: {
        int v0 = *(int *)((char *)s0 + 0x304);
        func_002A8578(s0, *(int *)(v0 + 0x168) + v0, *(int *)(v0 + 0x16C) + v0, 3, 0.0f, 0, 0);
        s0->step = s0->step + 1;
    }
    case 1:
        moveMotion(s0);
        break;
    case 2: {
        int v0 = *(int *)((char *)s0 + 0x304);
        func_002A8578(s0, *(int *)(v0 + 0x170) + v0, *(int *)(v0 + 0x174) + v0, 3, 0.0f, 0, 0);
        *(unsigned short *)((char *)s0 + 0x54A) = *(unsigned short *)((char *)s0 + 0x54A) - 0x32;
        s0->step = s0->step + 1;
    }
    case 3:
        if (moveMotion(s0) != 0)
            s0->step = 0;
        break;
    }
    if (s0->hp <= 0) {
        float *p = *(float **)((char *)s0 + 0xF0);
        p[1] = p[1] - s0->speedRate * 0.1f;
        if ((*(float **)((char *)s0 + 0xF0))[1] < -5.0f) {
            s0->step = 0;
            s0->mode = 2;
            s0->phase = 2;
            s0->stepArg = 0;
        }
    }
    *(float *)((char *)s0 + 0x600) = *(float *)((char *)s0 + 0x600) - s0->speedRate;
    if (*(float *)((char *)s0 + 0x600) <= 0.0f) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x60, a0, 0, 0, 0, 0);
        *(float *)((char *)s0 + 0x600) = fRand0_1() * 60.0f + 90.0f;
    }
    *(float *)((char *)s0 + 0x604) = *(float *)((char *)s0 + 0x604) - s0->speedRate;
    if (*(float *)((char *)s0 + 0x604) <= 0.0f) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x51, a0, 0, 0, 0, 0);
        *(float *)((char *)s0 + 0x604) = fRand0_1() * 4.0f + 8.0f;
    }
}
