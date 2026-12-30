/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/espSys.h"
#include "godhand/espSprite.h"

/* sn-2.95.3-136 matched TU. */




__attribute__((section(".text.func_003002B0")))
void func_003002B0(EspAnim *self, void *packet) {
    long *w = packet;
    /* (unsigned char): retail loads it unsigned (lbu, 0x3002BC); EspAnim has it as char */
    unsigned int t = (unsigned char)self->unk247[0];

    switch (t) {
    case 0:
        w[0] = 0x8000000044L;
        break;
    case 1:
        w[0] = 0x8000000048L;
        break;
    case 2:
        w[0] = 0x80000000A1L;
        break;
    case 3:
        w[0] = 0x8000000041L;
        break;
    case 4:
        w[0] = 0x8000000049L;
        break;
    case 5:
        w[0] = 0x8000000068L;
        break;
    case 6:
        w[0] = 0x8000000009L;
        break;
    case 7:
        w[0] = 0x8000000046L;
        break;
    case 8:
        w[0] = 0x80000000A4L;
        break;
    case 9:
        w[0] = 0x8000000042L;
        break;
    case 10:
        w[0] = 0x8000000006L;
        break;
    default:
        /* (unsigned char): as above (lbu, 0x3003C8) */
        func_002D9F68(self, D_0044FA38, (unsigned char)self->unk102[0], t);
        break;
    }
    w[1] = 0x42;
}
