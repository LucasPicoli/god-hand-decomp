/* sn-2.95.3-136 matched TU. */

#include "godhand/Slot1.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"
#include "godhand/rand.h"

#define SLOT1_KEY_STOP0     0x400000000L    /* trg: the button that stops reel 0 */
#define SLOT1_KEY_STOP1     0x100000000L
#define SLOT1_KEY_STOP2     0x800000000L
#define SLOT1_REEL_STOP     4               /* reel state that runs the stop */

/* The helpers are our guess. */

/* Bit b of a flag word, read with lwu and shifted with dsra (0x1E0D78, 0x1E0D7C). */
static __inline__ long ckFlag(unsigned int flag, int b)
{
    return ((long)flag >> b) & 1; /* (long): the 64-bit shift */
}

/* Whether sym is not other. Retail copies each symbol to a second register before its first test
 * and uses the copy from then on (0x1E0EF8 to 0x1E0F08, 0x1E0F18 to 0x1E0F24). Reading sym
 * through its address gives that copy; with return sym != other, 1011 for 1033 instructions. */
static __inline__ int isNotSym(int sym, int other)
{
    const int *p = &sym;

    return *p != other;
}

/* Whether a symbol may be banned on a line: 6 and 7 never are. The flag is a long set from an int,
 * as in cGameObj_idInRange: retail copies the compare to the flag and masks it with 0xFF where it
 * is tested (0x1E10E0-0x1E10E8, 0x1E0F30-0x1E0F38). Without the int, 1019 for 1033 instructions;
 * without the masks, 1006. */
static __inline__ long isBanSym(const int *sym)
{
    long ok = 0;

    if (isNotSym(*sym, 6)) {
        int not7 = isNotSym(*sym, 7);

        ok = not7;
    }
    return ok;
}

/* The same for a symbol that two reels show. */
static __inline__ long isSymPair(const int *a, const int *b)
{
    long ok = 0;

    if (isNotSym(*a, 6) && isNotSym(*a, 7)
        && isNotSym(*b, 6) && isNotSym(*b, 7)) {
        int same = *a == *b;

        ok = same;
    }
    return ok;
}

/* Ban the symbol on a place of the reel still turning. */
static __inline__ void banSymbol(int *line, const int *sym)
{
    if (isBanSym(sym) & 0xFF) {
        *line = *sym;
    }
}

static __inline__ void Slot1Reel_setState(Slot1Reel *reel, int state)
{
    reel->state = state;
    reel->step = 0;
    reel->phase = 0;
}

/* Start reel n's stop if it is turning. Retail forms the reel's address but loads the flag from
 * self (0x1E1214, 0x1E1224); read through reel, 30 words differ (of 1033). */
static __inline__ void Slot1_stopReel(Slot1 *self, int n)
{
    Slot1Reel *reel = &self->reel[n];

    if (ckFlag(self->reel[n].doneFlag, 1)) {
        Slot1Reel_setState(reel, SLOT1_REEL_STOP);
    }
}

/* Arm the marks of the three reels, then stop each turning reel when its button is pressed.
 * Before a stop, the reels that already stand decide what the reel is asked for: with none, the
 * drawn bonus on one, two or three rows; with one or two, the rows that can still line the bonus
 * up. With both others standing and no bonus drawn, or no row left for it, the symbols that would
 * complete a line are banned instead. Once all three stand, the spin sound stops and state 3
 * follows. */
__attribute__((section(".text.func_001E0CA8")))
void func_001E0CA8(Slot1 *self)
{
    switch (self->step) {
    case 0:
        self->endFlag &= ~(1 << SLOT1_END_STOP0);
        self->endFlag &= ~(1 << SLOT1_END_STOP1);
        self->endFlag &= ~(1 << SLOT1_END_STOP2);
        Slot1_setMark(self, 0, 1, 1);
        Slot1_setMark(self, 1, 1, 1);
        Slot1_setMark(self, 2, 1, 1);
        self->step++;
        /* fall through */
    case 1:
        if ((D_007474A0.trg & SLOT1_KEY_STOP0) && ckFlag(self->reel[0].doneFlag, 1)) {
            if (!ckFlag(self->endFlag, SLOT1_END_STOP1)
                && !ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                switch (irand() % 3) {
                case 0: /* tested apart from the default (0x1E0DD8) */
                default:
                    self->reel[0].wantSym[0] = self->payMode;
                    break;
                case 1:
                    self->reel[0].wantSym[0] = self->payMode;
                    self->reel[0].wantSym[2] = self->payMode;
                    break;
                case 2:
                    self->reel[0].wantSym[0] = self->payMode;
                    self->reel[0].wantSym[1] = self->payMode;
                    self->reel[0].wantSym[2] = self->payMode;
                    break;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP1)
                       && !ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->reel[1].stopSym[0] == self->payMode) {
                    self->reel[0].wantSym[0] = self->payMode;
                } else if (self->reel[1].stopSym[1] == self->payMode) {
                    self->reel[0].wantSym[0] = self->payMode;
                    self->reel[0].wantSym[1] = self->payMode;
                    self->reel[0].wantSym[2] = self->payMode;
                } else if (self->reel[1].stopSym[2] == self->payMode) {
                    self->reel[0].wantSym[2] = self->payMode;
                }
            } else if (!ckFlag(self->endFlag, SLOT1_END_STOP1)
                       && ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->reel[2].stopSym[0] == self->payMode) {
                    self->reel[0].wantSym[0] = self->payMode;
                    self->reel[0].wantSym[2] = self->payMode;
                } else if (self->reel[2].stopSym[1] == self->payMode) {
                    self->reel[0].wantSym[1] = self->payMode;
                } else if (self->reel[2].stopSym[2] == self->payMode) {
                    self->reel[0].wantSym[0] = self->payMode;
                    self->reel[0].wantSym[2] = self->payMode;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP1)
                       && ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->payMode == SLOT1_PAYMODE_ON) {
                    if (isSymPair(&self->reel[1].stopSym[0], &self->reel[2].stopSym[0]) & 0xFF) {
                        self->reel[0].banSym[0] = self->reel[1].stopSym[0];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[2].stopSym[2]) & 0xFF) {
                        self->reel[0].banSym[1] = self->reel[1].stopSym[1];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[2].stopSym[1]) & 0xFF) {
                        self->reel[0].banSym[3] = self->reel[1].stopSym[1];
                    }
                    if (isSymPair(&self->reel[1].stopSym[2], &self->reel[2].stopSym[2]) & 0xFF) {
                        self->reel[0].banSym[6] = self->reel[1].stopSym[2];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[2].stopSym[0]) & 0xFF) {
                        self->reel[0].banSym[7] = self->reel[1].stopSym[1];
                    }
                } else if (self->reel[1].stopSym[0] == self->payMode &&
                           self->reel[2].stopSym[0] == self->payMode) {
                    self->reel[0].wantSym[0] = self->payMode;
                } else if (self->reel[1].stopSym[1] == self->payMode) {
                    if (self->reel[2].stopSym[0] == self->payMode) {
                        self->reel[0].wantSym[2] = self->payMode;
                    } else if (self->reel[2].stopSym[1] == self->payMode) {
                        self->reel[0].wantSym[1] = self->payMode;
                    } else if (self->reel[2].stopSym[2] == self->payMode) {
                        self->reel[0].wantSym[0] = self->payMode;
                    } else {
                        banSymbol(&self->reel[0].banSym[0], &self->reel[1].stopSym[0]);
                        banSymbol(&self->reel[0].banSym[6], &self->reel[1].stopSym[2]);
                    }
                } else if (self->reel[1].stopSym[2] == self->payMode &&
                           self->reel[2].stopSym[2] == self->payMode) {
                    self->reel[0].wantSym[2] = self->payMode;
                } else {
                    banSymbol(&self->reel[0].banSym[0], &self->reel[1].stopSym[0]);
                    banSymbol(&self->reel[0].banSym[1], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[0].banSym[3], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[0].banSym[6], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[0].banSym[7], &self->reel[1].stopSym[2]);
                }
            }
            Slot1_stopReel(self, 0);
            Slot1_setMark(self, 0, 1, 0);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
            self->endFlag |= 1 << SLOT1_END_STOP0;
        } else if ((D_007474A0.trg & SLOT1_KEY_STOP1) && ckFlag(self->reel[1].doneFlag, 1)) {
            if (!ckFlag(self->endFlag, SLOT1_END_STOP0)
                && !ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                switch (irand() % 3) {
                case 0:
                default:
                    self->reel[1].wantSym[0] = self->payMode;
                    break;
                case 1:
                    self->reel[1].wantSym[0] = self->payMode;
                    self->reel[1].wantSym[2] = self->payMode;
                    break;
                case 2:
                    self->reel[1].wantSym[0] = self->payMode;
                    self->reel[1].wantSym[1] = self->payMode;
                    self->reel[1].wantSym[2] = self->payMode;
                    break;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && !ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->reel[0].stopSym[0] == self->payMode) {
                    self->reel[1].wantSym[0] = self->payMode;
                    self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[0].stopSym[1] == self->payMode) {
                    self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[0].stopSym[2] == self->payMode) {
                    self->reel[1].wantSym[1] = self->payMode;
                    self->reel[1].wantSym[2] = self->payMode;
                }
            } else if (!ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->reel[2].stopSym[0] == self->payMode) {
                    self->reel[1].wantSym[0] = self->payMode;
                    self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[2].stopSym[1] == self->payMode) {
                    self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[2].stopSym[2] == self->payMode) {
                    self->reel[1].wantSym[1] = self->payMode;
                    self->reel[1].wantSym[2] = self->payMode;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && ckFlag(self->endFlag, SLOT1_END_STOP2)) {
                if (self->payMode == SLOT1_PAYMODE_ON) {
                    if (isSymPair(&self->reel[0].stopSym[0], &self->reel[2].stopSym[0]) & 0xFF) {
                        self->reel[1].banSym[0] = self->reel[0].stopSym[0];
                    }
                    if (isSymPair(&self->reel[0].stopSym[0], &self->reel[2].stopSym[2]) & 0xFF) {
                        self->reel[1].banSym[3] = self->reel[0].stopSym[0];
                    }
                    if (isSymPair(&self->reel[0].stopSym[1], &self->reel[2].stopSym[1]) & 0xFF) {
                        self->reel[1].banSym[4] = self->reel[0].stopSym[1];
                    }
                    if (isSymPair(&self->reel[0].stopSym[2], &self->reel[2].stopSym[0]) & 0xFF) {
                        self->reel[1].banSym[5] = self->reel[0].stopSym[2];
                    }
                    if (isSymPair(&self->reel[0].stopSym[2], &self->reel[2].stopSym[2]) & 0xFF) {
                        self->reel[1].banSym[6] = self->reel[0].stopSym[2];
                    }
                } else if (self->reel[0].stopSym[0] == self->payMode) {
                    if (self->reel[2].stopSym[0] == self->payMode)
                        self->reel[1].wantSym[0] = self->payMode;
                    else if (self->reel[2].stopSym[2] == self->payMode)
                        self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[0].stopSym[1] == self->payMode &&
                           self->reel[2].stopSym[1] == self->payMode) {
                    self->reel[1].wantSym[1] = self->payMode;
                } else if (self->reel[0].stopSym[2] == self->payMode) {
                    if (self->reel[2].stopSym[0] == self->payMode)
                        self->reel[1].wantSym[1] = self->payMode;
                    else if (self->reel[2].stopSym[2] == self->payMode)
                        self->reel[1].wantSym[2] = self->payMode;
                } else {
                    banSymbol(&self->reel[1].banSym[0], &self->reel[0].stopSym[0]);
                    banSymbol(&self->reel[1].banSym[3], &self->reel[0].stopSym[0]);
                    banSymbol(&self->reel[1].banSym[4], &self->reel[0].stopSym[1]);
                    banSymbol(&self->reel[1].banSym[5], &self->reel[0].stopSym[2]);
                    banSymbol(&self->reel[1].banSym[6], &self->reel[0].stopSym[2]);
                }
            }
            Slot1_stopReel(self, 1);
            Slot1_setMark(self, 1, 1, 0);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
            self->endFlag |= 1 << SLOT1_END_STOP1;
        } else if ((D_007474A0.trg & SLOT1_KEY_STOP2) && ckFlag(self->reel[2].doneFlag, 1)) {
            if (!ckFlag(self->endFlag, SLOT1_END_STOP0)
                && !ckFlag(self->endFlag, SLOT1_END_STOP1)) {
                switch (irand() % 3) {
                case 0:
                default:
                    self->reel[2].wantSym[0] = self->payMode;
                    break;
                case 1:
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                    break;
                case 2:
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[1] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                    break;
                }
            } else if (!ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && ckFlag(self->endFlag, SLOT1_END_STOP1)) {
                if (self->reel[1].stopSym[0] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                } else if (self->reel[1].stopSym[1] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[1] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                } else if (self->reel[1].stopSym[2] == self->payMode) {
                    self->reel[2].wantSym[2] = self->payMode;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && !ckFlag(self->endFlag, SLOT1_END_STOP1)) {
                if (self->reel[0].stopSym[0] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                } else if (self->reel[0].stopSym[1] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[1] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                } else if (self->reel[0].stopSym[2] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                    self->reel[2].wantSym[2] = self->payMode;
                }
            } else if (ckFlag(self->endFlag, SLOT1_END_STOP0)
                       && ckFlag(self->endFlag, SLOT1_END_STOP1)) {
                if (self->payMode == SLOT1_PAYMODE_ON) {
                    if (isSymPair(&self->reel[1].stopSym[0], &self->reel[0].stopSym[0]) & 0xFF) {
                        self->reel[2].banSym[0] = self->reel[1].stopSym[0];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[0].stopSym[2]) & 0xFF) {
                        self->reel[2].banSym[1] = self->reel[1].stopSym[1];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[0].stopSym[1]) & 0xFF) {
                        self->reel[2].banSym[3] = self->reel[1].stopSym[1];
                    }
                    if (isSymPair(&self->reel[1].stopSym[2], &self->reel[0].stopSym[2]) & 0xFF) {
                        self->reel[2].banSym[6] = self->reel[1].stopSym[2];
                    }
                    if (isSymPair(&self->reel[1].stopSym[1], &self->reel[0].stopSym[0]) & 0xFF) {
                        self->reel[2].banSym[7] = self->reel[1].stopSym[1];
                    }
                } else if (self->reel[1].stopSym[0] == self->payMode &&
                           self->reel[0].stopSym[0] == self->payMode) {
                    self->reel[2].wantSym[0] = self->payMode;
                } else if (self->reel[1].stopSym[1] == self->payMode) {
                    if (self->reel[0].stopSym[0] == self->payMode) {
                        self->reel[2].wantSym[2] = self->payMode;
                    } else if (self->reel[0].stopSym[1] == self->payMode) {
                        self->reel[2].wantSym[1] = self->payMode;
                    } else if (self->reel[0].stopSym[2] == self->payMode) {
                        self->reel[2].wantSym[0] = self->payMode;
                    } else {
                        banSymbol(&self->reel[2].banSym[0], &self->reel[1].stopSym[0]);
                        banSymbol(&self->reel[2].banSym[6], &self->reel[1].stopSym[2]);
                    }
                } else if (self->reel[1].stopSym[2] == self->payMode &&
                           self->reel[0].stopSym[2] == self->payMode) {
                    self->reel[2].wantSym[2] = self->payMode;
                } else {
                    banSymbol(&self->reel[2].banSym[0], &self->reel[1].stopSym[0]);
                    banSymbol(&self->reel[2].banSym[1], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[2].banSym[3], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[2].banSym[6], &self->reel[1].stopSym[1]);
                    banSymbol(&self->reel[2].banSym[7], &self->reel[1].stopSym[2]);
                }
            }
            Slot1_stopReel(self, 2);
            Slot1_setMark(self, 2, 1, 0);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
            self->endFlag |= 1 << SLOT1_END_STOP2;
        }
        if (ckFlag(self->reel[0].doneFlag, 2) && ckFlag(self->reel[1].doneFlag, 2)
            && ckFlag(self->reel[2].doneFlag, 2)) {
            cSnd_SeStop(&D_005FEE00, self->spinSeId);
            self->step++;
        }
        break;
    case 2:
        self->state = 3;
        self->step = 0;
        self->phase = 0;
        break;
    }
}
