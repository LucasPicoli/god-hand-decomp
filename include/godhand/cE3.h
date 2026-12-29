/* include/godhand/cE3.h - cE3, the E3 trade-show demo flow.
 *
 * cE3 is a small state object: a state byte at 0x00 (0 = menu, 1 = demo
 * run), a menu cursor at 0x02 and the ending kind at 0x03. The menu draws
 * its two entries through printf_2E0D60 and moves the cursor with the pad
 * edges in D_007474A0 (0x2000 down, 0x8000 up). setEnding switches the
 * game into the ending and records which one.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CE3_H
#define GODHAND_CE3_H

#define CE3_STATE_MENU   0
#define CE3_STATE_DEMO   1
#define CE3_MENU_LAST    0x78       /* highest cursor value */

/* Bits and values of the game work's fields (gameWork.h) the E3 flow tests. */
#define CE3_PAD_DOWN   0x2000
#define CE3_PAD_UP     0x8000
#define CE3_ROOM_END   0x20             /* room id with no demo clock */
#define CE3_W_NO_CLOCK 0x4000           /* flags5E4: skip the clock stop test */
#define CE3_W_BLOCKED  0x2000000        /* flags5E4: no ending now */

/* The block D_00747A2C: the menu runs only while bit 0x800 of its flag word
 * (0x08) is set and GameWork.unk090 is non-zero. */
#define CE3_SYS_MENU_ON    0x800

typedef struct cE3 {
    unsigned char state;                /* 0x00 CE3_STATE_* */
    unsigned char phase;                /* 0x01 step of the demo run: 0 start the fade, 1 wait for it, 2 done */
    signed char cursor;                 /* 0x02 menu cursor: the E3 time limit in minutes, 0 = unlimited */
    unsigned char ending;               /* 0x03 which ending setEnding was given */
} cE3;

#endif
