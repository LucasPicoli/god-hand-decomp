/* sn-2.95.3-136 matched TU. */

/* cOmAttacker_moveCharge: an object that waits for the player to step close, rolls
 * a random charge length, then swings, pulses its sub-object and cools down.
 * It shares the actor base (method table at 0x214) with the enemies. */
#include "godhand/cEm00.h"
#include "godhand/vu0.h"
#include "godhand/cDamageUnit.h"

extern void func_002A8578(void *a0, int a1, int a2, float f12, int a3, int t0, int t1);
extern int moveMotion(void *a0);
extern void *Getplayer(void);
extern float fRand0_1(void);
extern float capVu0LengthSq(void *a0);
extern float Turn_dest(void *a0, void *a1, float f12, float f13);
extern float Adjust_theta(float f12);
extern void cOmSub_initMove1_pos(void *a0, void *a1, int a2, int a3, void *t0, float f12,
                                 float f13);
extern void cOmSub_setVibration(void *a0, int a1, int a2, float f12, float f13, float f14);
extern int cOmSub_move(void *a0);
extern int cSnd_SeCall_2CBA48(void *a, int b, int c, void *d, int e, int f, int g, int h);
extern void cSnd_SeStop(void *a0, int a1);
extern void cDamageUnit_SetDamageCollActive(cDamageUnit *a0, int a1);
extern char D_005FEE00[];

typedef struct cOmAttacker {
    char unk000[0x100];
    cVec rot;                           /* 0x100 */
    char unk110[0x104];
    cEm00Vt *vtable;                        /* 0x214 */
    char unk218[0x38];
    int objFlags;                       /* 0x250 */
    char unk254[0xA0];
    unsigned char mode;                 /* 0x2F4 */
    unsigned char phase;                /* 0x2F5 */
    unsigned char step;                 /* 0x2F6 */
    unsigned char stepArg;              /* 0x2F7 */
    char unk2F8[0xC];
    int resource;                       /* 0x304 */
    char unk308[0x2B0];
    int flags2;                         /* 0x5B8 */
    char unk5BC[0x44];
    cDamageUnit *dmgUnit;               /* 0x600 */
    char timer2[4];
    short timer;                        /* 0x608 */
    char unk60A[0x376];
    int roll;                           /* 0x980 which charge length was rolled, 1..3 */
    short wait;                         /* 0x984 frames left before the swing */
    char unk986[2];
    float scaleZ;                       /* 0x988 */
    char unk98C[4];
    char sub[0x160];                    /* 0x990 the swing's sub-object, a cOmSub */
    unsigned char swinging;             /* 0xAF0 */
    char unkAF1[3];
    int seHandle;                       /* 0xAF4 */
} cOmAttacker;

__attribute__((section(".text.cOmAttacker_moveCharge")))
void cOmAttacker_moveCharge(cOmAttacker *self)
{
    unsigned char fr[0x20] __attribute__((aligned(16)));
    cVec *p;
    cVec *pv;
    cVec *e;
    cVec *spos;
    cEm00 *player;
    float r;
    float ay;
    float z;
    float turn;
    float *d;

    p = CEM00_VCALL0(self, getPos);
    VU0_LQC2(4, p, 0);
    VU0_SQC2(4, fr, 0);
    player = Getplayer();
    pv = CEM00_VCALL0(player, getPos);
    VU0_LQC2(4, fr, 0);
    VU0_LQC2(5, pv, 0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, fr, 0);
    switch (self->step) {
        /* The do { } while (0) around steps 0 and 1 keeps abs.s above the li.s 1.5 as in
         * retail: its loop notes are a sched1 barrier, and the note aligns the step 0
         * label, which retail already holds at 0 mod 8. A plain barrier after the abs
         * pads a later label instead. */
        do {
    case 0:
            self->stepArg = 0;
            self->step = 1;
    case 1:
            ay = __builtin_fabsf(((float *)fr)[1]);
        } while (0);
        if (!(ay < 1.5f)) {
            break;
        }
        if (!(((float *)fr)[0] * ((float *)fr)[0] + ((float *)fr)[2] * ((float *)fr)[2] < 25.0f)) {
            return;
        }
        if (self->roll == 0) {
            r = fRand0_1();
            if (r <= 0.33f) {
                self->roll = 1;
            } else if (r <= 0.66f) {
                self->roll = 2;
            } else {
                self->roll = 3;
            }
            switch (self->roll) {
            case 0: case 1: self->wait = 0; break;
            case 2: self->wait = 0x96; break;
            case 3: self->wait = 0x12C; break;
            default: break;
            }
        }
        self->stepArg = 0;
        self->step = 2;
        break;
    case 2:
        if (self->wait <= 0) {
            float *dirv = (float *)(fr + 0x10);

            *(int *)(fr + 0x10) = 0;
            dirv[1] = 2.4f;
            z = 0.0f;
            ((float *)fr)[6] = z;
            dirv[3] = 1.0f;
            cOmSub_initMove1_pos(self->sub, self, 0, 0x50, dirv, 0.2f, z);
            cOmSub_setVibration(self->sub, 0, 5, z, 2.0f, 4.0f);
            if (self->dmgUnit != 0) {
                cDamageUnit_SetDamageCollActive(self->dmgUnit, 1);
            }
            SetEffect(0, 0x4A, self, 0, -1, 0xFFFFFFFFU);
            self->swinging = 1;
            self->objFlags = self->objFlags & 0xFFFFFFFD;
            self->flags2 = self->flags2 & ~0x2000;
            self->timer = 0x1E;
            spos = ((cEm00 *)self)->pos;
            player = Getplayer();
            turn = Turn_dest(spos, player->pos, self->rot.y, 3.14159274f);
            self->rot.y = self->rot.y + turn;
            self->rot.y = Adjust_theta(self->rot.y);
            self->seHandle = cSnd_SeCall_2CBA48(D_005FEE00, 0, 0x106, self, 0, 0, 0, 0);
            e = CEM00_VCALL0(self, getScale);
            self->scaleZ = e->z;
            self->step = 3;
            self->stepArg = 0;
        } else {
            if (25.0f <= capVu0LengthSq(fr)) {
                self->stepArg = 0;
                self->step = 1;
            }
        }
        self->wait = self->wait - 1;
        break;
    case 3:
        if (self->timer > 0) {
            self->timer = self->timer - 1;
            if (self->timer == 0) {
                int res = self->resource;

                func_002A8578(self, EM_RES_REC(res, 0xC), 0, 0.0f, 0, 0, 0);
            }
        } else {
            moveMotion(self);
        }
        if (cOmSub_move(self->sub) != 0) {
            return;
        }
        if (self->seHandle != 0) {
            cSnd_SeStop(D_005FEE00, self->seHandle);
            self->seHandle = 0;
        }
        self->stepArg = 0;
        self->step = 4;
        break;
    case 4:
        self->wait = 0x258;
        self->phase = 1;
        self->step = 0;
        self->stepArg = 0;
        break;
    }
}
