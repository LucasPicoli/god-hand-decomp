/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"

extern struct cGameObj *Getplayer(void);

extern int Obj0000_Get_Field_5FC_NE_Zero_12C748(char *a0);
extern unsigned int irand(void);
extern unsigned char D_005CB010;        /* nonzero: counters off */
extern char D_00747A2C[];               /* the game state block (cSaveLoadGlobals) */

/* Words of the game state block this check reads; cSaveLoad.h does not name them yet. */
#define GAMESTATE_MODE(g)   (*(int *)((g) + 0x10))              /* bit 0x8000 or 0x4000: a special battle */
#define GAMESTATE_ROOM(g)   (*(unsigned short *)((g) + 0x24))

#define EMMOVE_NO_COUNTER   0x100
#define ROOM_SPECIAL        0x45
#define EM_NO_EXCLUDED      0x250       /* never counters in room 0x45 */
#define EM_NO_SLOW_RECOVER  0x260       /* takes phase 0xA, step argument 0 */
#define COUNTER_FLASH       2.0f

/* Roll whether the enemy counters the hit it just took: no while counters are
 * off, it is busy or out of counter vital, and a per-kind roll on the counter
 * chance and the hits taken in a row decides. A counter restores the counter
 * vital (capped at hpMax), flashes, resets the hit count and starts the
 * counter phase. Returns 1 on a counter. */
__attribute__((section(".text.cEm00_rollCounterOnHit")))
int cEm00_rollCounterOnHit(cEm00 *self)
{
    struct cGameObj *player;
    int ok;

    player = Getplayer();
    if (D_005CB010 != 0) goto end;
    if (func_0026F1D8(self) != 0) goto end;
    if ((self->seqFlags & EMMOVE_NO_COUNTER) != 0) goto end;
    if (self->counterVital <= 0) goto end;
    if (0.0f < self->unk1740) goto end;
    if (Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)player) != 0) goto end;
    {
        char *g = D_00747A2C;
        int kind;

        if ((GAMESTATE_MODE(g) & 0x8000) != 0) {
            if (GAMESTATE_ROOM(g) == ROOM_SPECIAL) {
                if (self->emNo == EM_NO_EXCLUDED) goto end;
            }
        } else if ((GAMESTATE_MODE(g) & 0x4000) != 0) {
            if (GAMESTATE_ROOM(g) == ROOM_SPECIAL) {
                if (self->emNo == EM_NO_EXCLUDED) goto end;
            }
        }
        kind = self->take->kind;
        switch (kind) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 14: case 16: case 17: case 18: case 19: case 20: case 21:
        case 22: case 23: case 24: case 25: case 26: case 27:
        case 43: case 45:
            switch ((int)self->counterChance) {
            case 1:
                ok = 0;
                if ((irand() % 6) == 0) ok = 1;
                break;
            case 2:
                ok = 0;
                if ((irand() & 3) == 0) ok = 1;
                break;
            case 0:
            default:
                ok = 0;
                break;
            }
            break;
        case 8: case 9: case 10: case 11:
        {
            unsigned int th;
            unsigned int d;

            switch ((int)self->counterChance) {
            case 1:
                d = 10;
                switch (self->hitCount) {
                case 0:
                    th = 1;
                    break;
                case 1:
                    th = 3;
                    break;
                case 2:
                    th = 7;
                    break;
                case 3:
                case 4:
                default:
                /* chance 2 with two hits jumps here: retail keeps one copy of this arm */
                one_in_8:
                    th = 8;
                    break;
                }
                break;
            case 2:
                d = 10;
                switch (self->hitCount) {
                case 2:
                    goto one_in_8;
                default:
                    th = 9;
                    break;
                case 0:
                    th = 3;
                    break;
                case 1:
                    th = 5;
                    break;
                }
                break;
            case 0:
            default:
                ok = 0;
                /* the clean form loses the shared ok test below */
                goto check;
            }
            ok = irand() % d < th;
        }
            break;
        case 85:
        default:
            ok = 0;
            break;
        }
    }
check:
    if (ok == 0) goto end;
    {
        int cv = self->counterVital;

        if (self->hpMax <= cv) {
            self->hp = self->hpMax;
        } else {
            self->hp = cv;
        }
    }
    self->hitFlash = COUNTER_FLASH;
    self->hitSeSlot = -1;
    self->hitSeKey = 0;
    self->hitCount = 0;
    if (self->emNo == EM_NO_SLOW_RECOVER) {
        self->stepArg = 0;
        self->phase = 0xA;
        self->mode = 0;
    } else {
        self->mode = 1;
        self->phase = 9;
        self->stepArg = 0;
    }
    self->step = 0;
    return 1;
/* every failed check: the clean early returns change the delay slots */
end:
    return 0;
}
