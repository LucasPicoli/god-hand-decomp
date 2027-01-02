/* include/godhand/sftrnHn.h - the 0x1C0-byte Sofdec transport handle (CRI libsfd, src/cod/0035c0.c).
 *
 * The 64-bit fields are time stamps, durations and their units (sd, so long here).
 * Field names are ours, from SFTST_Create and SFTST_Calc; offsets are exact. A
 * field nobody has named yet stays as unkNNN.
 */
#ifndef GODHAND_SFTRNHN_H
#define GODHAND_SFTRNHN_H

#include "godhand/sftimTrk.h"
#include "godhand/newlibString.h"

#define SFTRN_HN_SIZE   0x1C0
#define SFTRN_USEC_SEC  1000000     /* one second in microseconds */

typedef struct SftrnHn {
    int used;                           /* 0x000 */
    /* unsigned: sftst_DebWrite reads both with lwu (0x35CD68, 0x35CD6C) */
    unsigned int unk04;                 /* 0x004 1 stops the output */
    unsigned int unk08;                         /* 0x008 set while the output is running */
    int one0C;                          /* 0x00C */
    int cnt10;                          /* 0x010 */
    int histPos;                        /* 0x014 */
    int hist[60];                       /* 0x018 */
    SftimStamp in;                      /* 0x108 last stream stamp (sd 0x35C948, 0x35C950) */
    SftimStamp ref;                     /* 0x118 last clock stamp (sd 0x35C958, 0x35C960) */
    SftimStamp out;                     /* 0x128 last output stamp (sd 0x35C968, 0x35C970) */
    long id138;                         /* 0x138 */
    long usecA;                         /* 0x140 */
    long usec148;                       /* 0x148 */
    long usecB;                         /* 0x150 */
    long unk158;                        /* 0x158 */
    long usecC;                         /* 0x160 */
    long unk168;                        /* 0x168 */
    long usec170;                       /* 0x170 */
    long unk178;                        /* 0x178 clock time of the anchor, -1 before one */
    long unk180;                        /* 0x180 output time of the anchor */
    long unk188;                        /* 0x188 latest stream time */
    int unk190[10];                     /* 0x190 counters, max and min errors */
    int unk1B8;                         /* 0x1B8 */
    char unk1BC[4];
} SftrnHn;                              /* 0x1C0 */
typedef char SftrnHn_size_check[sizeof(SftrnHn) == SFTRN_HN_SIZE ? 1 : -1];

extern void sftst_ResetHist(SftrnHn *hn);
extern void sftst_DebInit(void);
extern void SFTST_Create(SftrnHn *tst);
extern void Obj35C0_SetField_0_C4C0(SftrnHn *tst, int used);
/* Set id138 and usecA, usec148 and usecB, unk158 and usecC, unk168 and usec170 from p[0], p[1]. */
extern void Obj35C0_CopyPair_138_C4C8(SftrnHn *tst, long *p);
extern void Obj35C0_CopyPair_148_C4E0(SftrnHn *tst, long *p);
extern void Obj35C0_CopyPair_158_C4F8(SftrnHn *tst, long *p);
extern void Obj35C0_CopyPair_168_C510(SftrnHn *tst, long *p);
/* Set cnt10 if n is positive. */
extern void Obj35C0_SetField10_IfPositive_C528(SftrnHn *tst, int n);
/* Push the difference diff and return the moving average. */
extern int sftst_UpdateMovAve(SftrnHn *hn, int diff);
/* Take adj off the history. */
extern void sftst_ModifyHist(SftrnHn *hn, int adj);
/* Add a line with the handle's numbers to the debug log (0035cc80.c). */
extern void sftst_DebWrite(SftrnHn *hn);
extern char D_00459AA8[];              /* the line's format */
/* Turn the stream stamp in and the clock stamp ref into the output stamp out. */
extern void SFTST_Calc(SftrnHn *hn, SftimStamp *in, SftimStamp *ref, SftimStamp *out);

#endif
