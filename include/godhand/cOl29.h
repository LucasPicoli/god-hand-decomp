/* include/godhand/cOl29.h - cOl29, an object that slides open and shut. */
#ifndef GODHAND_COL29_H
#define GODHAND_COL29_H

#include "godhand/cOmBase.h"
#include "godhand/cOmSub.h"

/* The cOl29 record. The base is cOmBase, as for the other cOl* objects (cOl0e.h). The factory
 * allocates 0x770 bytes for it (0x317914). */
typedef struct cOl29 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cOmSub move;                        /* 0x600 the slide (0x17F794, 0x17F8FC) */
    char unk760[0x764 - 0x760];
    unsigned char open;                 /* 0x764 what cOl29::isOpen returns: 1 after setOpenFix or
                                         * the opening slide (0x17F7FC), 0 after setCloseFix or the
                                         * closing slide (0x17F964). Mode 0 clears it each time it
                                         * runs (0x17F6B0, D_003BDAB0's first entry) */
    unsigned char sliding;              /* 0x765 1 from the start of a slide (0x17F7D8, 0x17F948)
                                         * to its end (0x17F800, 0x17F968); mode 0 clears it too */
    char unk766[0x770 - 0x766];
} cOl29;

typedef char cOl29_move_check[(int)&((cOl29 *)0)->move == 0x600 ? 1 : -1];
typedef char cOl29_open_check[(int)&((cOl29 *)0)->open == 0x764 ? 1 : -1];
typedef char cOl29_sliding_check[(int)&((cOl29 *)0)->sliding == 0x765 ? 1 : -1];
typedef char cOl29_size_check[sizeof(cOl29) == 0x770 ? 1 : -1];

#endif /* GODHAND_COL29_H */
