/* sn-2.95.3-136 matched TU. */
#include "godhand/cEvent.h"
#include "godhand/cutCmd.h"
#include "godhand/cMessage.h"

#define EVENT_FLAG_CUT_ACTIVE 0x20000000        /* D_00747A84 bit: a cutscene is running */

/* The 0xE500 command read as a cut record: its end frame at +2. */
typedef struct CutRange {
    char unk00[2];
    unsigned short endFrame;            /* 0x02 */
} CutRange;

extern unsigned int D_00747A84;

/* Nonzero while a cutscene runs and the current cut frame is still short of this command's end
 * frame. */
__attribute__((section(".text.CutStep_isBeforeEndFrame")))
int CutStep_isBeforeEndFrame(cMessageWin *self)
{
    float frame;

    if ((D_00747A84 & EVENT_FLAG_CUT_ACTIVE) == 0)
        return 0;
    frame = cEvent_getCutFrame(&D_00586AF0);
    /* (CutRange *): the command at cmd holds a cut record */
    if ((float)((CutRange *)self->cmd)->endFrame <= frame)
        return 0;
    return 1;
}
