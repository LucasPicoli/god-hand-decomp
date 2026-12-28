/* sn-2.95.3-136 */
#include "godhand/CustomIDPanel.h"
#include "godhand/DogRace.h"

#define PANEL_ELEM         4      /* the element that slides */
#define PANEL_SLIDE_X      400

/* Slides the panel's item in or out for the given step: 0 shows it off to the left,
 * 1 shows it in place, 2 pulses its colour and slides it in, 3 slides it out. */
__attribute__((section(".text.func_001EDC28")))
void func_001EDC28(DogRaceUi *self, unsigned char step)
{
    CustomIDColor from, to;

    switch (step) {
    default:
    case 0:
        CustomIDWork_ResetColorAnim(&self->elem[PANEL_ELEM]);
        CustomIDWork_SetOffsetPosX(&self->elem[PANEL_ELEM], -PANEL_SLIDE_X);
        func_001ED700(self, PANEL_ELEM, 0);
        break;
    case 1:
        CustomIDWork_ResetColorAnim(&self->elem[PANEL_ELEM]);
        CustomIDWork_SetOffsetPosX(&self->elem[PANEL_ELEM], 0);
        func_001ED700(self, PANEL_ELEM, 1);
        break;
    case 2:
        from.a = 0x80; from.b = 0x80; from.g = 0x80; from.r = 0x80;
        to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0x80;
        CustomIDWork_SetColorAnimSin(&self->elem[PANEL_ELEM],
                                     COL_FROM_WORD(*(unsigned int *)&from),
                                     COL_FROM_WORD(*(unsigned int *)&to), 6);
        CustomIDWork_SetMoveOffsetPosX(&self->elem[PANEL_ELEM], -PANEL_SLIDE_X, 0, 12);
        func_001ED700(self, PANEL_ELEM, 1);
        break;
    case 3:
        CustomIDWork_SetMoveOffsetPosX(&self->elem[PANEL_ELEM], 0, PANEL_SLIDE_X, 8);
        func_001ED700(self, PANEL_ELEM, 1);
        break;
    }
}
