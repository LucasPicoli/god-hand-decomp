/* include/godhand/cutCmd.h - cutscene frame-range commands (sn code at 0x2B2D88..).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CUTCMD_H
#define GODHAND_CUTCMD_H

#define CUT_CURRENT            0xFF     /* cut number meaning "the cut that is playing" */

/* A cut number of a command record: a halfword that the player also reads as a byte. */
typedef union CutNo {
    unsigned short w;
    unsigned char b;
} CutNo;

typedef struct CutFrmRec {
    char unk00[2];
    CutNo first;                        /* 0x2 */
    unsigned short firstFrame;          /* 0x4 */
    CutNo last;                         /* 0x6 */
    unsigned short lastFrame;           /* 0x8 */
} CutFrmRec;

extern float cEvent_getCutFrame(void *ev);

#endif /* GODHAND_CUTCMD_H */
