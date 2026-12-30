/* include/godhand/JukeBox.h - the casino jukebox screen.
 *
 * JukeBox owns one cIDBase at 0x30 (the on-screen ID object: a cIDBaseObj and
 * 8 bytes up to 0x78) and the loaded data file whose handle sits at 0x80. JukeBox_Execute runs the
 * whole screen from one call; func_001F5A98 loads and sets it up, JukeBox_Release
 * tears it down.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. Fields nobody has named stay as unkNN.
 */
#ifndef GODHAND_JUKEBOX_H
#define GODHAND_JUKEBOX_H

#include "godhand/cIDBase.h"

#define JUKEBOX_ID_NO       0x1E    /* ID data slot of the jukebox screen */
#define JUKEBOX_ID_OFFSET   0x30
#define JUKEBOX_BGM_NONE    (-2)

typedef struct JukeBoxObj {
    unsigned char type;         /* 0x00 index into the hook table D_003BF0E0; 2 fades out */
    unsigned char state;        /* 0x01 index into D_003BF0F8 */
    unsigned char step;         /* 0x02 */
    unsigned char stepArg;      /* 0x03 */
    unsigned char done;         /* 0x04 set when the player leaves */
    unsigned char bgmFirst;     /* 0x05 the picked BGM has not been started yet */
    char pad06[2];
    int delay;                  /* 0x08 frames before the BGM starts; starts at 10 */
    int cur;                    /* 0x0C the list shown; starts at 1 */
    int slot[4];                /* 0x10 one flag per list: [0] mirrors a bit of the save flags,
                                 * [1] to [3] D_00747A24 bits 26, 25 and 24 */
    int entry;                  /* 0x20 the picked entry */
    int bgmEvent;               /* 0x24 id of the running BGM event */
    char unk28[8];
    cIDBaseObj idBase;          /* 0x30 */
    char unk78[8];
    void *dataFile;             /* 0x80 loaded file, 0 if none */
} JukeBoxObj;

/* One frame: run the step hook for `type`, then move and draw the ID object. */
void Entry_runHookAndDraw(JukeBoxObj *self);

/* Show or hide ID entries 0 to 7 from the list flags and the current list (001f6680.c). */
void func_001F6680(JukeBoxObj *self);

#endif
