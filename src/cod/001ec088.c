/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cSnd.h"

#define DOGRACE_DOOR_STEP   0.31415927f     /* pi / 10 */
#define DOGRACE_DOOR_OPEN   1.5707964f      /* pi / 2 */

/* Each frame, swing the two door halves of every starting box whose request bit is set, a tenth
 * of pi per frame, open to +-pi/2 or back to 0. Box i's two doors are scroll[2 * i] and
 * scroll[2 * i + 1], which DogRace_Initialize looks up as "_5door_r", "_5door_l" down to
 * "_1door_r", "_1door_l" (0x42BBE8..0x42BC78). With bit i + 6 of word 0x54 set: while bit i + 1
 * is clear, turn them towards pi/2 and -pi/2, and once both are there set bit i + 1, clear bit
 * i + 6 and play sound key 0; while it is set, turn them back towards 0 and clear both bits once
 * both are there. */
__attribute__((section(".text.func_001EC088")))
void func_001EC088(DogRace *self)
{
    int i;
    /* locals: retail loads both before the loop (0x1EC0CC to 0x1EC0E0), and the 0.0f used in it
     * inside (0x1EC26C) */
    float step = DOGRACE_DOOR_STEP;
    float open = DOGRACE_DOOR_OPEN;

    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        /* locals: retail works both out before the first test (0x1EC0E8, 0x1EC0F0) */
        int doorR = i * 2;
        int doorL = i * 2 + 1;
        /* locals are our guess: retail neither shows nor rules them out */
        int openBit = i + 1;
        int reqBit = i + 6;

        if (TestBit(&self->unk54, reqBit)) {
            if (self->scroll[doorR] != 0 && self->scroll[doorL] != 0) {
                if (!TestBit(&self->unk54, openBit)) {
                    /* a byte: retail masks it before the test (0x1EC1E8, 0x1EC2DC) */
                    unsigned char done = 0;

                    self->scroll[doorR]->rot.y += step;
                    if (open <= self->scroll[doorR]->rot.y) {
                        self->scroll[doorR]->rot.y = open;
                        done++;
                    }
                    cModel_calcParts(self->scroll[doorR]);
                    self->scroll[doorL]->rot.y -= step;
                    if (self->scroll[doorL]->rot.y <= -open) {
                        self->scroll[doorL]->rot.y = -open;
                        done++;
                    }
                    cModel_calcParts(self->scroll[doorL]);
                    if (done == 2) {
                        SetBit(&self->unk54, openBit);
                        ClrBit(&self->unk54, reqBit);
                        /* retail passes the first object's rot (+0x100) as the sound position */
                        cSnd_SeCall(&D_005FEE00, 2, 0, &self->scroll[doorR]->rot.x, 0, 0);
                    }
                } else {
                    unsigned char done = 0;

                    self->scroll[doorR]->rot.y -= step;
                    if (self->scroll[doorR]->rot.y <= 0.0f) {
                        self->scroll[doorR]->rot.y = 0.0f;
                        done++;
                    }
                    cModel_calcParts(self->scroll[doorR]);
                    self->scroll[doorL]->rot.y += step;
                    if (0.0f <= self->scroll[doorL]->rot.y) {
                        self->scroll[doorL]->rot.y = 0.0f;
                        done++;
                    }
                    cModel_calcParts(self->scroll[doorL]);
                    if (done == 2) {
                        ClrBit(&self->unk54, openBit);
                        ClrBit(&self->unk54, reqBit);
                    }
                }
            }
        }
    }
}
