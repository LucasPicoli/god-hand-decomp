/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, CustomIDWork_pulseSlot clone with the CustomIDPanel colour idiom */
#include "godhand/CustomIDPanel.h"

extern CustomIDSlotTbl D_0042B5D0;      /* element number for each of the five slots */

#define IDWORK_FIRST  0x60              /* first CustomIDWork inside the display */
#define IDWORK_SIZE   0x7C
#define PULSE_FRAMES  12

/* Starts (on) or resets (off) the sine colour pulse of the element slot maps
 * to, from mid-grey to white, both at half alpha; slots above 4 do nothing. */
__attribute__((section(".text.CustomIDPanel_pulseSlotColor")))
void CustomIDPanel_pulseSlotColor(char *self, unsigned char slot, int on, int base)
{
    CustomIDSlotTbl tbl;
    union { unsigned int w; CustomIDColor c; } from;
    CustomIDColor to;

    if (slot < 5) {
        tbl = D_0042B5D0;
        if (on) {
            from.w = (unsigned short)base;
            from.c.a = 0x80; from.c.b = 0x80; from.c.g = 0x80; from.c.r = 0x80;
            to.r = 0xFF; to.g = 0xFF; to.b = 0xFF; to.a = 0x80;
            /* the display has no record type yet; its CustomIDWorks start at IDWORK_FIRST */
            CustomIDWork_SetColorAnimSin(
                (CustomIDWork *)(self + (tbl.w[slot] * IDWORK_SIZE + IDWORK_FIRST)),
                COL_FROM_WORD(from.w), COL_FROM_WORD(*(unsigned int *)&to), PULSE_FRAMES);
        } else {
            /* untyped as above */
            CustomIDWork_ResetColorAnim(
                (CustomIDWork *)(self + (tbl.w[slot] * IDWORK_SIZE + IDWORK_FIRST)));
        }
    }
}
