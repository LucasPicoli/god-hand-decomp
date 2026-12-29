/* TU: cRoomJump - recovered C++ class. */
#include "godhand/gameWork.h"
#include "include_asm.h"

extern float *cRoomJump_getRecord(void *a0, int a1, unsigned char a2);

__attribute__((section(".text.cRoomJump_setNextPos")))
void cRoomJump_setNextPos(void *a0, unsigned short a1, unsigned char a2, float *a3)
{
    float *src; float w; int idx = a1 & 0xFFFF;
    src = cRoomJump_getRecord(a0, idx, a2);
    if (src != 0) {
        D_007474A0.startPos[0] = src[0];
        D_007474A0.startPos[1] = src[1];
        D_007474A0.startPos[2] = src[2];
        w = src[3];
        if (w < -3.1415927410125732f) { D_007474A0.startAngle = w * 0.01745329238474369f; }
        else if (w > 3.1415927410125732f) { D_007474A0.startAngle = w * 0.01745329238474369f; }
        else { D_007474A0.startAngle = w; }
    } else {
        D_007474A0.startPos[0] = 0;
        D_007474A0.startPos[1] = 0;
        D_007474A0.startPos[2] = 0;
        D_007474A0.startAngle = 0;
    }
    if (a3 != 0) {
        float t0 = D_007474A0.startPos[0];
        float t1 = D_007474A0.startPos[1];
        float t2 = D_007474A0.startPos[2];
        float t3 = D_007474A0.startAngle;
        a3[0] = t0;
        a3[1] = t1;
        a3[2] = t2;
        a3[3] = t3;
    }
    D_007474A0.nextRoom = (short)idx;
    D_007474A0.kindB = 0;
}
