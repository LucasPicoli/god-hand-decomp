/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, as=sn */

extern void cSnd_SeCallGlobal(void *unused, int slot, short key, void *voice);
extern int D_007474A0;                  /* the game state block; pad edges at 0x1A0 */
extern unsigned char *D_003C23A4;       /* the script manager */

#define PAD_PREV    0x1000001000000L    /* pad edges that move the cursor back */
#define PAD_NEXT    0x2000002000000L    /* pad edges that move the cursor on */
#define PAD_OK      0x10000000L         /* pad edge that confirms */
#define PAD_EDGE(g) (*(long *)((g) + 0x1A0))
#define SE_MOVE     0x15F
#define SE_OK       0x15E
#define SCRIPT_CHOICE  0xBEC            /* script manager word the choice goes to */

/* A script runner (ScriptRun in src/cod/001169d8.c) on a choice command. */
typedef struct ScriptCmd ScriptCmd;
typedef struct ScriptChoice {
    char unk00[0xC];
    unsigned char mode;                 /* 0x0C */
    unsigned char phase;                /* 0x0D */
    unsigned char step;                 /* 0x0E */
    unsigned char stepArg;              /* 0x0F */
    char unk10[4];
    int flags;                          /* 0x14 */
    char unk18[0x8C - 0x18];
    ScriptCmd *cmd;                     /* 0x8C */
    int cmdTime;                        /* 0x90 */
    unsigned short cursor;              /* 0x94 the picked entry */
    unsigned short count;               /* 0x96 entries */
} ScriptChoice;

extern void func_002B4768(ScriptChoice *run, int *time, ScriptCmd **cmd);

/* Choice with wrap-around: the pad moves the cursor through the entries,
 * wrapping at both ends, with a sound when it moves; the confirm edge hands the
 * choice to the script manager and ends the command. */
__attribute__((section(".text.ScriptRun_choiceWrap")))
void ScriptRun_choiceWrap(ScriptChoice *run)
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
        pick = run->count - 1;
    } else {
        pick = 0;
        if ((short)run->count - 1 >= cur) {
            pick = raw;
            run->cursor = pick;
            goto stored; /* one store after an if/else gives movz */
        }
    }
    run->cursor = pick;
stored:
    g2 = (char *)&D_007474A0;
    if (PAD_EDGE(g2) & PAD_OK) {
        *(short *)(D_003C23A4 + SCRIPT_CHOICE) = pick;
        cSnd_SeCallGlobal(run, 0, SE_OK, 0);
        run->flags &= ~1;
        run->flags &= ~0x20;
        run->flags |= 0x400;
        func_002B4768(run, &run->cmdTime, &run->cmd);
        run->mode = 2;
        run->phase = 0;
        run->step = 0;
        run->stepArg = 0;
    }
}
