/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/CustomIDWork.h"
#include "godhand/DogRace.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"

extern void CustomIDWork_SetScaleAnimNormal(void *a0, int a1, float a2, float a3);
extern void CustomIDWork_SetDisp(void *a0, int a1);

/* Set the three colour bytes of x to 0x80 one at a time and clear alpha; retail keeps every
 * step. */
#define GREY(x) \
    ((((((((x) & ~0x00FF0000) | 0x00800000) & ~0x0000FF00) | 0x00008000) & ~0x000000FF) \
      | 0x00000080) & ~0xFF000000)

/* Advance the panel's intro: step 0 fades in and shrinks the first icon into place; steps 1
 * and 2 swap to the next icon once introTimer runs out, step 3 to the last one (a sound
 * at 0xF while each waits); step 4 fades it out (sound at 0x14); step 5 hides the icons;
 * nothing while DOGRACE_UI_F_INTRO is clear. */
__attribute__((section(".text.func_001ED848")))
void func_001ED848(DogRaceUi *self) {
    int c0, c1, c2, c3, c4, c5, c6, c7;

    long fl;

    /* flags is loaded with lwu (0x1ED86C), hence the unsigned cast. */
    fl = (unsigned int)self->flags;
    if ((fl & DOGRACE_UI_F_INTRO) == 0) {
    } else {
        switch (self->introStep) {
        case 0: {
            CustomIDWork *w0 = &self->elem[0];
            CustomIDWork_SetColorAnimNormal_2D68D8(w0, COL_FROM_WORD(GREY(c1)),
                                                   COL_FROM_WORD(GREY(c0) | 0x80000000), 0x14);
            CustomIDWork_SetScaleAnimNormal(w0, 0xA, 6.0f, 1.5f);
            CustomIDWork_SetDisp(w0, 1);
            self->introStep += 1;
            self->introTimer = 0x1E;
            break;
        }
        case 1:
            if (self->introTimer == 0) {
                CustomIDWork *w1;
                CustomIDWork_SetDisp(&self->elem[0], 0);
                w1 = &self->elem[1];
                CustomIDWork_SetColorAnimNormal_2D68D8(w1, COL_FROM_WORD(GREY(c2)),
                                                       COL_FROM_WORD(GREY(c3) | 0x80000000), 0x14);
                CustomIDWork_SetScaleAnimNormal(w1, 0xA, 6.0f, 1.5f);
                CustomIDWork_SetDisp(w1, 1);
                self->introStep += 1;
                self->introTimer = 0x1E;
            } else {
                if (self->introTimer == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, &D_005CAFF0->eye.x, 0, 0);
                }
                self->introTimer -= 1;
            }
            break;
        case 2:
            if (self->introTimer == 0) {
                CustomIDWork *w2;
                CustomIDWork_SetDisp(&self->elem[1], 0);
                w2 = &self->elem[2];
                CustomIDWork_SetColorAnimNormal_2D68D8(w2, COL_FROM_WORD(GREY(c4)),
                                                       COL_FROM_WORD(GREY(c5) | 0x80000000), 0x14);
                CustomIDWork_SetScaleAnimNormal(w2, 0xA, 6.0f, 1.5f);
                CustomIDWork_SetDisp(w2, 1);
                self->introStep += 1;
                self->introTimer = 0x1E;
            } else {
                if (self->introTimer == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, &D_005CAFF0->eye.x, 0, 0);
                }
                self->introTimer -= 1;
            }
            break;
        case 3:
            if (self->introTimer == 0) {
                CustomIDWork_SetDisp(&self->elem[2], 0);
                CustomIDWork_SetDisp(&self->elem[3], 1);
                self->introStep += 1;
                self->introTimer = 0x1E;
            } else {
                if (self->introTimer == 0xF) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB0, &D_005CAFF0->eye.x, 0, 0);
                }
                self->introTimer -= 1;
            }
            break;
        case 4:
            if (self->introTimer == 0) {
                CustomIDWork_SetColorAnimNormal_2D68D8(&self->elem[3],
                                                       COL_FROM_WORD(GREY(c6) | 0x80000000),
                                                       COL_FROM_WORD(GREY(c7)), 0xA);
                self->introStep += 1;
                self->introTimer = 0xA;
            } else {
                if (self->introTimer == 0x14) {
                    cSnd_SeCall(&D_005FEE00, 2, 0xB1, &D_005CAFF0->eye.x, 0, 0);
                }
                self->introTimer -= 1;
            }
            break;
        case 5:
            if (self->introTimer == 0) {
                Panel_hideIcons(self);
            } else {
                self->introTimer -= 1;
            }
            break;
        }
    }
}
