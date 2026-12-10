/* sn-2.95.3-136 matched TU. */

/* cEm00_stepFollowTurn: an enemy step machine. Step 0 starts motion 0x215C/0x2160 and sets
 * unk590 to 0.04 of (unk580 - pos); step 1 turns toward unk580, adds the scaled unk590
 * to pos while seqFlags bit 2 is set, else turns toward a point 4 or 2 units beside
 * the player picked by emNo; step 2 starts motion 0x2154/0x2158 and arms timerB at
 * 120..179; step 3 turns to the player and ends in phase 0x37 within 3.5 units. */
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/vu0.h"

extern void cCollisionSolidManage_SetActive(void *a0, void *a1, int a2);
extern cGameObj *Getplayer(void);
extern float capVu0Atan2(float a, float b);
extern void MtxInitRotY(void *a0, float angle);
extern void sceVu0ApplyMatrix(void *a0, void *a1, void *a2);
extern int moveMotion(void *a0);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float f);
extern void cObjBase_addNullSpeed(void *a0, float f);
extern unsigned int irand(void);
extern char D_00462FC0[];

/* 0x1724 sits in cEm00.h's unk1724 byte run; it is a float here. */
#define EM_F1724(self) (*(float *)((char *)(self) + 0x1724))
/* turn rate: speedRate radians times 30 degrees */
#define TURN_30DEG 0.5235988f

__attribute__((section(".text.cEm00_stepFollowTurn")))
void cEm00_stepFollowTurn(cEm00 *self)
{
    char *myPos;
    char buf[0x70] __attribute__((aligned(16)));

    cCollisionSolidManage_SetActive(D_00462FC0, self, 0);
    EM_F1724(self) = 300.0f;
    self->emFlags2 |= 4;
    switch (self->step) {
    case 0: {
        int res = EM_RES(self);
        char *p;
        char *target;
        float *d;

        self->unk1864 = 0;
        func_002A8578(self, EM_RES_REC(res, 0x215C), EM_RES_REC(res, 0x2160), 3, 0.0f, 0, 0);
        p = (char *)self->pos;
        target = (char *)&self->unk580;
        VU0_SQC2_VF0(buf, 0x10);
        CEM00_REGALLOC_NUDGE(self);
        VU0_LQC2(4, target, 0x0);
        VU0_LQC2(5, p, 0x0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x10);
        VU0_LQC2(4, buf + 0x10, 0x0);
        VU0_SQC2(4, buf, 0x0);
        d = &self->unk590.x;
        if (d != (float *)buf) {
            float t0 = *(float *)(buf + 0x0);
            float t1 = *(float *)(buf + 0x4);
            float t2;

            d[0] = t0;
            *(volatile float *)&d[1] = t1;
            t2 = *(volatile float *)(buf + 0x8);
            d[2] = t2;
        }
        {
            float k = 0.04f;

            VU0_LQC2(4, self, 0x590);
            VU0_LOAD_SCALAR(5, k);
        }
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, self, 0x590);
        self->timerA = 0;
        self->step += 1;
    }
        /* fallthrough */
    case 1:
        self->hitFlash = 2.0f;
        if (self->seqFlags & 4) {
            char *pos;
            char *t;
            float k;

            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * TURN_30DEG);
            k = self->speedRate;
            t = buf + 0x10;
            VU0_LQC2(4, &self->unk590, 0x0);
            VU0_SQC2(4, buf, 0x10);
            VU0_LQC2(4, buf, 0x10);
            VU0_LOAD_SCALAR(5, k);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, buf, 0x10);
            VU0_LQC2(4, t, 0x0);
            VU0_SQC2(4, buf, 0x0);
            pos = (char *)self->pos;
            VU0_VADD_XYZ_IP(pos, 0, buf);
            self->timerA = 1;
        } else if (self->timerA != 0) {
            cGameObj *pl;
            char *plPos;
            char *pos;
            float *s;
            float ang;

            VU0_SQC2_VF0(buf, 0x0);
            pl = Getplayer();
            CEM00_REGALLOC_NUDGE(self);
            myPos = (char *)self->pos;
            CEM00_REGALLOC_NUDGE(self);
            plPos = (char *)pl->pos;
            s = (float *)(buf + 0x10);
            pos = myPos;
            VU0_SQC2_VF0(buf, 0x60);
            CEM00_REGALLOC_NUDGE(self);
            VU0_LQC2(4, plPos, 0x0);
            VU0_LQC2(5, pos, 0x0);
            VU0_VSUB_XYZ(4, 4, 5);
            VU0_SQC2(4, buf, 0x60);
            VU0_LQC2(4, buf + 0x60, 0x0);
            VU0_SQC2(4, buf, 0x10);
            if ((float *)buf != s) {
                *(float *)(buf + 0x0) = *(float *)(buf + 0x10);
                *(float *)(buf + 0x4) = *(float *)(buf + 0x14);
                *(float *)(buf + 0x8) = *(float *)(buf + 0x18);
            }
            ang = capVu0Atan2(*(float *)buf, *(float *)(buf + 0x8));
            MtxInitRotY(buf + 0x20, ang);
            *(float *)(buf + 0x0) = 0.0f;
            *(float *)(buf + 0x4) = 0.0f;
            *(float *)(buf + 0x8) = 0.0f;
            switch (self->emNo) {
            case 0x270:
                *(float *)buf = 4.0f;
                break;
            case 0x271:
                *(float *)buf = -4.0f;
                break;
            case 0x272:
                *(float *)buf = 2.0f;
                break;
            case 0x273:
                *(float *)buf = -2.0f;
                break;
            case 0x274:
                break;
            }
            sceVu0ApplyMatrix(buf, buf + 0x20, buf);
            {
                cGameObj *who = Getplayer();
                char *whoPos = (char *)who->pos;

                VU0_LQC2(4, buf, 0x0);
                VU0_LQC2(5, whoPos, 0x0);
            }
            VU0_VADD_XYZ(4, 4, 5);
            VU0_SQC2(4, buf, 0x0);
            cGameObj_SetTgtTurn((cGameObj *)self, (cVec *)buf, self->speedRate * TURN_30DEG);
        } else {
            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * TURN_30DEG);
        }
        if (moveMotion(self) != 0)
            self->step += 1;
        cObjBase_addNullSpeed_Rotation(self, 1.0f);
        cObjBase_addNullSpeed(self, 1.0f);
        break;
    case 2: {
        int res = EM_RES(self);
        unsigned int r;

        func_002A8578(self, EM_RES_REC(res, 0x2154), EM_RES_REC(res, 0x2158), 0xA, 0.0f, 0, 0);
        self->timer = 150.0f;
        r = irand() % 0x3C;
        self->step += 1;
        self->timerB = r + 0x78;
    }
        /* fallthrough */
    case 3: {
        cGameObj *pl = Getplayer();

        cGameObj_SetTgtTurn((cGameObj *)self, pl->pos, self->speedRate * 0.09817477f);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation(self, 1.0f);
        cObjBase_addNullSpeed(self, 1.0f);
        if (self->playerDist < 12.25f) {
            self->mode = 0;
            self->phase = 0x37;
            self->step = 0;
            self->stepArg = 0;
        }
        break;
    }
    }
}
