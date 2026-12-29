/* sn-2.95.3-136 matched TU. */
#include "godhand/fileBuf.h"
#include "godhand/gsPacket.h"
#include "godhand/newlibStdio.h"

/* Debug printf at cell (x, y) of an 8x8 grid: draws nothing when the row is more than a cell above
 * the screen or below twice its height plus a cell, or x starts past the right edge. Otherwise
 * formats into D_0061B298, faults on purpose (a store to 0x11111111) if the text reached 0x1FF
 * characters, cuts it at the right edge and draws it at depth 0. */
__attribute__((section(".text.func_002E0DE8")))
void func_002E0DE8(short x, short y, int color, const char *fmt, ...)
{
    /* Cell height and width. Retail divides by an 8 held in s4 (0x2E0E1C, 0x2E0EC0) and tests a
     * second 8 for zero (0x2E0EBC). With one variable for both, or 8 written for the height,
     * 14 words differ; with 8 written everywhere, 73 for 76 instructions. */
    int cellH = 8;
    int cellW = 8;
    short py = y * cellH;
    short px = x * cellW;
    int n, room;

    if (py < -cellH || py > D_003C118C * 2 + cellH || px >= D_003C1180)
        return;
    /* the arguments start at the saved t0 (sp+0xB0, 0x2E0E7C), written as in 003260.c */
    n = vsprintf(D_0061B298, fmt, (char *)__builtin_next_arg(fmt) - 0x20);
    if (n + 1 >= 0x200) {
        *(int *)0x11111111 = 0;  /* faults on purpose */
    }
    room = D_003C1180 - px;
    if (room < n * cellW) {
        room /= cellW;
        if (room < 0)
            return;
        D_0061B298[room] = 0;
    }
    func_002E0F18(D_0061B298, px, py, color, 0);
}
