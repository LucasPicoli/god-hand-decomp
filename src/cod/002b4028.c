/* sn-2.95.3-136 matched TU. */
#include "godhand/stepObj.h"
#include "godhand/gameWork.h"
#include "godhand/cSnd.h"
#include "godhand/cMessDrawFontCode.h"

/* sn-2.95.3-136, as=sn */

#define PAD_PREV    0x1000001000000L    /* pad edges that move the cursor back */
#define PAD_NEXT    0x2000002000000L    /* pad edges that move the cursor on */
#define PAD_OK      0x10000000L         /* pad edge that confirms */
#define PAD_EDGE(g) (*(long *)((g) + 0x1A0))
#define SE_MOVE     0x15F
#define SE_OK       0x15E
#define SCRIPT_CHOICE  0xBEC            /* script manager word the choice goes to */

/* Choice with wrap-around: the pad moves the cursor through the entries,
 * wrapping at both ends, with a sound when it moves; the confirm edge hands the
 * choice to the script manager and ends the command. */
__attribute__((section(".text.ScriptRun_choiceWrap")))
void ScriptRun_choiceWrap(cMessageWin *run)
{
    char *g;
    char *g2;
    int old;
    int pick;
    int cur;
    int raw;

    g = (char *)&D_007474A0;
    run->flags |= 0x20;
    old = (short)run->cursor;
    if (PAD_EDGE(g) & PAD_PREV) {
        run->cursor = run->cursor - 1;
    }
    if (PAD_EDGE(g) & PAD_NEXT) {
        run->cursor = run->cursor + 1;
    }
    if ((short)run->cursor != old) {
        cSnd_SeCallGlobal(run, 0, SE_MOVE, 0);
    }
    raw = run->cursor;
    cur = (short)run->cursor;
    if (cur < 0) {
        pick = run->entryNum - 1;
    } else {
        pick = 0;
        if ((short)run->entryNum - 1 >= cur) {
            pick = raw;
            run->cursor = pick;
            goto stored; /* one store after an if/else gives movz */
        }
    }
    run->cursor = pick;
stored:
    g2 = (char *)&D_007474A0;
    if (PAD_EDGE(g2) & PAD_OK) {
        /* (unsigned char *): a raw offset past cMessage's fields */
        *(short *)((unsigned char *)D_003C23A4 + SCRIPT_CHOICE) = pick;
        cSnd_SeCallGlobal(run, 0, SE_OK, 0);
        run->flags &= ~1;
        run->flags &= ~0x20;
        run->flags |= 0x400;
        func_002B4768(run, &run->cmdTime, &run->cmd);
        run->mode = 2;
        run->state = 0;
        run->sub = 0;
        run->unk0F = 0;
    }
}
