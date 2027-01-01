/* sn-2.95.3-136 matched TU. */
/* C++ built with -O0: this stays in a register while the other arguments go to the stack
 * (0x30776C..0x307774). In C self goes to the stack too: classFADE_setOt is 18 for 19
 * instructions. */
extern "C" {
#include "godhand/classFADE.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"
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

/* Draws one frame of the fade as a flat quad, and counts it. When the time is up the fade stops,
 * or with FADE_STATE_HOLD stays on its last colour and sets FADE_STATE_DONE. Does nothing while
 * the fade isn't running or FLAGS5E0_BIT_NO_FADE is set. */
__attribute__((section(".text.func_00307388")))
void classFADE::func_00307388()
{
    int diff;
    unsigned char r, g, b, a;
    unsigned int color;
    PolyCtx ctx;

    if (func_003077E8(FLAGS5E0_BIT_NO_FADE)) {
        return;
    }
    /* retail flips the bit, then masks it (0x3073C8, 0x3073D0); !(state & FADE_STATE_RUN): 212
     * for 214 instructions */
    if ((state ^ FADE_STATE_RUN) & FADE_STATE_RUN) {
        return;
    }
    if (time == count) {
        if (!(state & FADE_STATE_HOLD)) {
            state = 0;
        } else {
            state |= FADE_STATE_DONE;
        }
        r = col2.c[0];
        g = col2.c[1];
        b = col2.c[2];
        a = col2.c[3];
        /* retail jumps into the other arm (0x307444), and the jump over it that the compiler
         * puts after this one is still there (0x30744C). The drawing after the if/else
         * instead: 212 for 214 instructions; in both arms: 288 */
        goto draw;
    } else {
        r = col.c[0];
        diff = col2.c[0] - r;
        r += count * diff / time;
        g = col.c[1];
        diff = col2.c[1] - g;
        g += count * diff / time;
        b = col.c[2];
        diff = col2.c[2] - b;
        b += count * diff / time;
        a = col.c[3];
        diff = col2.c[3] - a;
        a += count * diff / time;
        count++;
        /* Jump into this arm: retail branches here from the finished fade (0x307444). */
draw:
        func_00307840(&ctx);
        ctx.mode = POLYCTX_TEST | POLYCTX_ALPHA;
        if (state & FADE_STATE_ON_TOP2) {
            ctx.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
        } else if (state & FADE_STATE_ON_TOP) {
            ctx.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
        } else {
            ctx.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GREATER);
        }
        ctx.alpha = alpha;
        color = a << 24 | b << 16 | g << 8 | r;
        /* 0xFFFFL: the depth is a 64-bit value (__floatdisf at 0x30764C); 0xFFFF: 210 for 214 */
        func_0015C928(x, y, 0xFFFFL - kind, w, h, color, 0.0f, &ctx, otMin, otMax, 0);
    }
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

/* Does nothing. */
__attribute__((section(".text.func_003077B0")))
void classFADE::func_003077B0()
{
}
