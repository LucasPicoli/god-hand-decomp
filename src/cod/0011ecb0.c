/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cSnd.h"
#include "godhand/globals.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cOmFadeProp.h"
#include "godhand/cOmSub.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/sceVu0.h"

extern void cEmManage_SetPlCatched(void *a0);
extern void CallWithAndClearField698_12AC28(void *a0);
extern void func_0012B928(void *a0);
extern void func_001299F0(void *a0, void *a1, void *a2, int a3, float f12);
extern void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
extern void func_00124EC0(void *a0);
extern int moveMotion(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern void func_0012C0F8(void *a0, int a1);
extern void func_0012C348(void *a0, int a1);
extern void MtxInitRotY(void *a0, float angle);
extern float Adjust_theta(float f12);
extern unsigned int D_00747A24;
extern unsigned short D_00747A50;
extern char D_005864F0[];
extern int D_00747A0C;

typedef struct { int w[25]; } B100;

__attribute__((section(".text.func_002A2358")))
void func_002A2358(void *a0, char *d, char *s)
{
    *(long *)(d + 0x0) = *(long *)(s + 0x0);
    *(B100 *)(d + 0x8) = *(B100 *)(s + 0x78);
    *(B100 *)(d + 0x6C) = *(B100 *)(s + 0xDC);
    *(B100 *)(d + 0xD0) = *(B100 *)(s + 0x140);
    *(B100 *)(d + 0x134) = *(B100 *)(s + 0x1A4);
    *(B100 *)(d + 0x1FC) = *(B100 *)(s + 0x14);
    *(B100 *)(d + 0x198) = *(B100 *)(s + 0x274);

    *(int *)(d + 0x260) = 0;
    *(float *)(d + 0x264) = 255.0f;
    *(unsigned char *)(d + 0x268) = *(unsigned char *)(s + 0x26C);
    *(unsigned char *)(d + 0x269) = *(unsigned char *)(s + 0x26D);
    *(unsigned char *)(d + 0x26A) = *(unsigned char *)(s + 0x10);
    *(unsigned char *)(d + 0x26B) = 0;
    *(unsigned short *)(d + 0x26C) = *(unsigned short *)(s + 0x26E);
    *(unsigned short *)(d + 0x26E) = *(unsigned short *)(s + 0x270);
    *(unsigned short *)(d + 0x270) = *(unsigned short *)(s + 0x272);
    *(unsigned short *)(d + 0x272) = 0;
}

#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGameObj.h"
#include "godhand/cObj.h"

__attribute__((section(".text.func_0011ECB0")))
void func_0011ECB0(void *a0)
{
    cGameObj *s1 = a0;
    char *s3;
    int flag = 0;
    char frame[0x90] __attribute__((aligned(16)));

    s1->hitFlash = 5.0f;
    s1->objFlags = s1->objFlags | 0x10000;
    *(int *)((char *)s1 + 0x15F4) = *(int *)((char *)s1 + 0x15F4) | 0x2000;
    s3 = *(char **)((char *)s1 + 0x694);
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(D_005864F0);
    s1->objFlags = s1->objFlags | 0x10000;
    switch (s1->step) {
    case 0:
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        if (D_00747A50 == 0x203 && s3 != 0) flag = 1;
        if (D_00747A50 == 0x403 && s3 != 0) flag = 1;
        if (D_00747A50 == 0x803 && s3 != 0) flag = 1;
        if (D_00747A50 == 0x4F && s3 != 0) flag = 1;
        if (flag != 0) {
            float *d;
            char *t;

            VU0_SQC2_VF0(frame, 0x40);
            VU0_SQC2_VF0(frame, 0x50);
            *(float *)(frame + 0x50) = 0.0f;
            *(float *)(frame + 0x54) = (*(float **)((char *)s1 + 0xF0))[1];
            *(float *)(frame + 0x58) = 0.0f;
            MtxInitRotY(frame, s1->rot.y);
            d = *(float **)(s3 + 0xF0);
            if (d != (float *)(frame + 0x50)) {
                d[0] = *(float *)(frame + 0x50);
                d[1] = *(float *)(frame + 0x54);
                d[2] = *(float *)(frame + 0x58);
            }
            t = frame + 0x80;
            *(float *)(frame + 0x40) = 0.0706f;
            *(float *)(frame + 0x44) = 0.0f;
            *(float *)(frame + 0x48) = -3.9432f;
            VU0_LQC2(4, frame + 0x40, 0);
            VU0_SQC2(4, frame, 0x80);
            sceVu0ApplyMatrix(t, frame, t);
            VU0_LQC2(4, t, 0);
            VU0_SQC2(4, frame, 0x70);
            d = *(float **)(s3 + 0xF0);
            VU0_LQC2(4, frame + 0x70, 0);
            VU0_SQC2(4, frame, 0x80);
            VU0_VADD_XYZ_IP(frame, 0x80, d);
            VU0_LQC2(4, t, 0);
            VU0_SQC2(4, frame, 0x60);
            d = *(float **)((char *)s1 + 0xF0);
            if (d != (float *)(frame + 0x60)) {
                d[0] = *(float *)(frame + 0x60);
                d[1] = *(float *)(frame + 0x64);
                d[2] = *(float *)(frame + 0x68);
            }
            *(float *)(s3 + 0x104) = s1->rot.y + 3.1415927f;
            *(float *)(s3 + 0x104) = Adjust_theta(*(float *)(s3 + 0x104));
        } else {
            float *buf = (float *)frame;
            float y;

            buf[0] = -0.0706f;
            buf[1] = 0.0f;
            buf[2] = 3.9432f;
            buf[3] = 1.0f;
            y = buf[1];
            func_001299F0(s1, s3, buf, 0, y);
        }
        cEm00_GetPlMotion(s3, 0x1B, 0.0f, 0.0f);
        *(int *)((char *)s1 + 0x15B0) = 1;
        *(int *)((char *)s1 + 0x15B4) = 0;
        *(short *)((char *)s1 + 0x56E) = 0x3C;
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        (s1->step)++;
        /* fallthrough */
    case 1:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            if (s1->hp > 0) {
                pl00_clearMotionCam(s1, 0, 0);
                *(char *)((char *)s1 + 0x2F4) = 1;
                *(char *)((char *)s1 + 0x2F5) = 4;
                *(char *)((char *)s1 + 0x2F6) = 0;
                *(char *)((char *)s1 + 0x2F7) = 0;
            } else {
                D_00747A24 |= 8;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        if (*(int *)((char *)s1 + 0x15B4) > 0)
            *(int *)((char *)s1 + 0x15B4) = *(int *)((char *)s1 + 0x15B4) - 1;
        if ((s1->seqFlags & 1) != 0
            && *(int *)((char *)s1 + 0x15B4) <= 0) {
            *(int *)((char *)s1 + 0x15B4) = 5;
            if (s3 != 0)
                func_0012C0F8(s1, (int)(*(float *)(s3 + 0x76C) * 12.0f));
            func_0012C348(s1, 2);
        }
        if ((s1->seqFlags & 2) != 0
            && *(int *)((char *)s1 + 0x15B0) != 0) {
            *(int *)((char *)s1 + 0x15B0) = 0;
            if (s3 != 0)
                func_0012C0F8(s1, (int)(*(float *)(s3 + 0x76C) * 12.0f));
            if (s1->hp <= 0) {
                s1->hp = 0;
                cSnd_DieDemoStart(&D_005FEE00);
                cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
                *(short *)((char *)s1 + 0x434) = s1->motionFlags | 8;
            }
            func_0012C348(s1, 2);
        }
        break;
    }
}




#define FADEPROP_MOVING       0x100     /* flags2: set while func_001AD5C8's move runs */
#define FADEPROP_OPEN_ANGLE   0.959931076f  /* 55 degrees */

static __inline__ cOmBase *getPart(cOmFadeProp *self, int i)
{
    int frame[3];

    return cOmBase_childAt(&self->base, frame, i);
}

static __inline__ void movePart(cOmFadeProp *self, float dist)
{
    cVec v;
    float z;

    v.x = 0.0f;
    v.y = dist;
    v.z = 0.0f;
    v.w = 1.0f;
    z = v.x;
    /* cast: cOmBase starts with cObj's fields */
    cOmSub_initMove1_pos(&self->move, (struct cObj *)self, -1, 0x3C, &v, 0.2f, z);
    cOmSub_setVibration(&self->move, 0, 5, z, 1.0f, 2.0f);
}

/* Mode 1 of a cOmFadeProp: start its move and swing parts 1 and 2 open (phase 1, or phase 2
 * without them), wait, then run the move and go to mode 3. */
__attribute__((section(".text.func_001AD0D0")))
void func_001AD0D0(cOmFadeProp *self)
{
    switch (self->base.phase) {
    case 0:
        if (self->triggered == 1)
            break;
        self->moving = 1;
        if (self->slide == 0)
            movePart(self, self->dist);
        else
            movePart(self, -self->dist);
        self->base.flags2 &= ~FADEPROP_MOVING;
        if (getPart(self, 1))
            getPart(self, 1)->rot.y = 0.0f;
        if (getPart(self, 2))
            getPart(self, 2)->rot.y = 0.0f;
        self->timer = 20;
        self->turnSpeed = 0.03926991f;
        if (getPart(self, 1) && getPart(self, 2)) {
            self->base.phase = 1;
            self->base.step = 0;
            self->base.stepArg = 0;
        } else {
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        /* fallthrough */
    case 1:
        self->turnSpeed += 0.052359879f;
        getPart(self, 1)->rot.z -= self->turnSpeed;
        getPart(self, 2)->rot.z += self->turnSpeed;
        if (getPart(self, 1)->rot.z < -FADEPROP_OPEN_ANGLE) {
            getPart(self, 1)->rot.z = -FADEPROP_OPEN_ANGLE;
            getPart(self, 2)->rot.z = FADEPROP_OPEN_ANGLE;
            self->turnSpeed *= -0.5f;
        }
        if (self->timer < 0) {
            getPart(self, 1)->rot.z = -FADEPROP_OPEN_ANGLE;
            getPart(self, 2)->rot.z = FADEPROP_OPEN_ANGLE;
            self->timer = 10;
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        self->timer--;
        break;
    case 2:
        if (self->timer < 0) {
            self->base.step = 0;
            self->base.stepArg = 0;
            self->base.phase = 3;
            /* cast: cOmBase starts with cObj's fields */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x84, (cObj *)self, 0, 0, 0, 0);
        }
        self->timer--;
        break;
    case 3:
        if (cOmSub_move(&self->move) != 0)
            break;
        self->triggered = 1;
        self->base.mode = 3;
        self->moving = 0;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
}

#define SET_ENT(e, a, b, x, y, vy)                  \
    {                                               \
        float *v;                                   \
        float *w;                                   \
                                                    \
        func_003A52F0(e, 0, 0x30);                  \
        *(unsigned char *)(e + 0x2) = a;            \
        *(unsigned char *)(e + 0x3) = b;            \
        *(float *)(e + 0x4) = x;                    \
        *(float *)(e + 0x8) = y;                    \
        v = (float *)(e + 0x10);                    \
        *(int *)(e + 0x10) = 0;                     \
        v[1] = vy;                                  \
        v[2] = 0.0f;                                \
        v[3] = 1.0f;                                \
        w = (float *)(e + 0x20);                    \
        *(int *)(e + 0x20) = 0;                     \
        w[1] = vy;                                  \
        w[2] = 0.0f;                                \
        w[3] = 1.0f;                                \
    }

__attribute__((section(".text.func_00284548")))
void func_00284548(void *a0, int a1)
{
    char *e;

    if (a1 != 0xFFFF)
        return;
    if (a0 == 0)
        return;
    e = D_00585720;
    SET_ENT(e, 0x11, 0x11, 1.0f, 0.15f, -0.2f)
    e += 0x30;
    SET_ENT(e, 0x11, 0x11, 1.0f, 0.15f, -0.3f)
    e += 0x30;
    SET_ENT(e, 0x12, 0x12, 1.0f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x12, 0x13, 0.66f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x12, 0x13, 0.33f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x13, 0x13, 1.0f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x13, 0x14, 0.33f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x16, 0x16, 1.0f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x16, 0x17, 0.66f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x16, 0x17, 0.33f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x17, 0x17, 1.0f, 0.11f, 0.0f)
    e += 0x30;
    SET_ENT(e, 0x17, 0x18, 0.33f, 0.11f, 0.0f)
}

typedef struct {
    char pad0[0x80];
    char *parts[64];
} Owner;

typedef struct {
    float f[10];
} TblEnt;

typedef struct {
    TblEnt a[5];
    float b[8];
} Tbl;



extern Tbl D_0041F250;


#define PART(bit, idv, fexpr)                                           \
    if ((*(int *)(t + 0xC) & (bit)) && n < 2) {                         \
        *(short *)(s->parts[n + 0xF] + 0x90) = (idv);                                  \
        *(short *)(s->parts[n + 0x11] + 0x90) = (idv);                                 \
        *(float *)(s->parts[n + 0xF] + 0x40) = (fexpr);                               \
        n++;                                                            \
    }

__attribute__((section(".text.func_0016BCE0")))
void func_0016BCE0(Owner *s, unsigned short a1)
{
    unsigned char n = 0;
    char *t;

    t = func_002C9008(&D_005FEC58, a1);
    if (t == 0)
        return;
    PART(0x10, 0x30C7, D_0041F250.a[D_00747A0C].f[1])
    if ((*(int *)(t + 0xC) & 0x20) && n < 2) {
        *(short *)(s->parts[n + 0xF] + 0x90) = 0x30C8;
        *(short *)(s->parts[n + 0x11] + 0x90) = 0x30C8;
        *(float *)(s->parts[n + 0xF] + 0x40) = D_0041F250.a[D_00747A0C].f[2];
        *(int *)(s->parts[n + 0x29] + 0x2C) &= ~0x8000000;
        n++;
    }
    PART(0x40, 0x30C9, D_0041F250.a[D_00747A0C].f[3])
    PART(0x80, 0x30CA, D_0041F250.a[D_00747A0C].f[4])
    PART(0x100, 0x30CB, D_0041F250.b[D_00747A0C])
    PART(0x200, 0x30CC, D_0041F250.a[D_00747A0C].f[6])
    PART(0x400, 0x30CD, D_0041F250.a[D_00747A0C].f[7])
    PART(0x800, 0x30CE, D_0041F250.a[D_00747A0C].f[8])
    PART(0x1000, 0x30CF, D_0041F250.a[D_00747A0C].f[9])
    PART(0x8, 0x30C6, D_0041F250.a[D_00747A0C].f[0])
    if (n != 0)
        *(int *)(s->parts[0xF] + 0x2C) &= ~0x8000000;
    if (n >= 2)
        *(int *)(s->parts[0x10] + 0x2C) &= ~0x8000000;
}
