/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

extern int Obj35C0_GetIndexed_1F30_C338(void *hn, int id);
extern int Obj35C0_GetIndexed_1F34_C368(void *hn, int id);

/* Whether both the video (condition 5, tested with sfply_EnoughViData at 003298f0.c:77) and the
 * audio (condition 6, tested by SFAOAP_ExecServer, 0034b738.c:10) are ready: prepared (0x1F30) or
 * already ended (0x1F34, see sfply_IsAnyoneTerm). One whose condition is 0 counts as ready.
 * Each |= in its own statement, and the last if, are what matches: with one | expression 14 words
 * differ (of 44), and returning the && itself is 41 for 44 instructions. */
__attribute__((section(".text.sfply_IsPrepEnd")))
int sfply_IsPrepEnd(void *hn)
{
    int video;
    int audio;

    if (GetArrayElemA0C_35A1C8(hn, 5) == 0) {
        video = 1;
    } else {
        video = Obj35C0_GetIndexed_1F30_C338(hn, 6);
        video |= Obj35C0_GetIndexed_1F34_C368(hn, 6);
    }
    if (GetArrayElemA0C_35A1C8(hn, 6) == 0) {
        audio = 1;
    } else {
        audio = Obj35C0_GetIndexed_1F30_C338(hn, 7);
        audio |= Obj35C0_GetIndexed_1F34_C368(hn, 7);
    }
    if (video != 0 && audio != 0)
        return 1;
    return 0;
}
