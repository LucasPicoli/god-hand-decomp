/* sn-2.95.3-136 matched TU. */
/* C++ built with -O0: this stays in a register while the other arguments go to the stack
 * (0x30776C..0x307774). In C self goes to the stack too: classFADE_setOt is 18 for 19
 * instructions. */
extern "C" {
#include "godhand/classFADE.h"
#include "godhand/globals.h"
#include "godhand/gsPacket.h"
}

/* Begins a fade from col to col2 over time frames, doubled at 60 FPS, across the whole screen.
 * type picks the blend: 0 mixes by the colour's alpha, 1 adds, 2 subtracts. */
__attribute__((section(".text.classFADE_start")))
void classFADE::start(unsigned int kind, unsigned int state, unsigned int type, unsigned int col,
                      unsigned int col2, unsigned int time)
{
    this->col.word = col;
    this->col2.word = col2;
    this->kind = kind;
    this->state = state | FADE_STATE_RUN;
    this->time = time;
    this->time <<= D_00747A04;
    count = 0;
    x = (0x800 - D_003C1180 / 2) << 4;
    y = D_00586B80 << 4;
    w = 0x2000;
    h = 0x1C00;
    switch (type) {
    case 0:
        alpha = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        break;
    case 1:
        alpha = GS_SET_ALPHA(1, 2, 2, 0, 0x80);
        break;
    case 2:
        alpha = GS_SET_ALPHA(1, 0, 2, 2, 0x80);
        break;
    }
    setOt(7, 1);
}

/* Stops the fade. */
__attribute__((section(".text.classFADE_kill")))
void classFADE::kill()
{
    state = 0;
}

/* Returns the state byte, FADE_STATE_*. */
__attribute__((section(".text.classFADE_status")))
int classFADE::status()
{
    return state;
}

/* Sets the list kind and position the quad is queued with. */
__attribute__((section(".text.classFADE_setOt")))
void classFADE::setOt(int ot, int pri)
{
    otMin = ot;
    otMax = pri;
}
