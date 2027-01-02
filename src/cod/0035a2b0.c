/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Set the timing area tim of hn to its start values: the clocks the library has itself (the audio
 * and the user's clock are set later), no time stamps yet (-5, -1 or the largest int), speed 1000
 * (normal), and no callbacks. */
__attribute__((section(".text.SFTIM_InitHn")))
void SFTIM_InitHn(SftimHn *hn, SftimWork *tim)
{
    int i;

    SFTIM_SetTimeFn(hn, sftim_GetTimeNone, 0);
    SFTIM_SetTimeFn(hn, sftim_GetTimeVsync, 1);
    SFTIM_SetTimeFn(hn, 0, 2);
    SFTIM_SetTimeFn(hn, func_0035AD00, 3);
    SFTIM_SetTimeFn(hn, 0, 4);
    SFTIM_SetTimeFn(hn, sftim_GetTimeExtClock, 5);
    tim->usrIsSkipFn = 0;
    SFTIM_InitTcode(&tim->tc);
    SFTIM_InitTtu(&tim->rec[3], 0);
    SFTIM_InitTtu(&tim->rec[0], 0x7FFFFFFF);
    SFTIM_InitTtu(&tim->rec[1], -1);
    SFTIM_InitTtu(&tim->rec[2], -1);
    SFTIM_InitTtu(&tim->rec[4], -1);
    SFTIM_InitTtu(&tim->rec[5], 0x7FFFFFFF);
    tim->unk144 = 0;
    tim->unk148 = 0;
    tim->clockBase = -1;
    tim->audioPts = -1;
    tim->f160 = 0;
    tim->f164 = 0;
    tim->unk168 = 0;
    for (i = 0; i < SFTIM_SMPL_NUM; i++)
        tim->unk16C[i] = 0;
    tim->smplHz = 1;
    tim->unk1F0 = 0;
    tim->smplWr = 0;
    tim->smplRd = 0;
    for (i = 0; i < SFTIM_SMPL_NUM; i++)
        tim->totSmpl[i] = 0;
    tim->frmTime = -5;
    tim->frmUnit = 1;
    tim->f284 = -5;
    tim->f288 = 1;
    tim->unk28C = -1;
    tim->unk290 = 1;
    tim->unk294 = -5;
    tim->unk298 = 0x7FFFFFFF;
    tim->unk29C = 0;
    tim->unk2A0 = 0x7FFFFFFF;
    tim->unk2A4 = 0;
    tim->vsync = 0;
    tim->speed = 1000;
    tim->unk2B0 = 0;
    tim->unk2B4 = 0;
    tim->unk2B8 = 1;
    tim->unk2BC = 100;
    tim->unk2C0 = -1.0f;
    tim->unk2C4 = 0;
    tim->unk2C8 = -1.0f;
    tim->takeOffTime = -1;
    tim->unk2D0 = tim->vsync;
    tim->extClockFn = 0;
    tim->lastPos = -5;
    tim->total = 0;
    tim->lastTick = 1;
    tim->extClockArg1 = -1;
    tim->extClockArg2 = 0;
    tim->usrCb.fn = 0;
    tim->usrCb.a1 = 0;
    tim->usrCb.a2 = 0;
}
