/* SN ProDG ee-gcc 2.95.3 matched TU. */
/* src/cod/00262aa8.c - func_00262AA8, the next action of a cEm00 enemy.
 *
 * The enemy step functions call it while the enemy is free to act. It returns
 * 1 when it moved the enemy to another action (mode, phase, step and stepArg
 * are set) and 0 when the enemy keeps what it is doing.
 *
 * In order:
 *   1. Reactions that do not depend on the player: the slide, the timers at
 *      0x1734 and 0x770, the idle approach, the walk to a fire or to a
 *      neighbour (cEm00_startGotoToFire, cEm00_startGotoToNearEma2).
 *   2. Early exits: the player is dead, the scene flag D_00747A84 bit
 *      0x01000000 is set, the manager holds the enemies back (unk5B5), or
 *      the player is caught or apologising (cEmManage_CkPlCatched,
 *      cEmManage_CkPlSorry).
 *   3. Rules for single kinds (emNo 0x208, 0x211, 0x22F, 0x256, 0x265,
 *      0x278, 0x27E) and the bomb reaction.
 *   4. The attack choice. Switches on emNo (0x200..0x27E) pick an attack
 *      from the squared distance to the player (playerDist), the angle to
 *      the player and to the wall point, the game level and irand(). Most
 *      arms end in the same four byte stores and return 1.
 *
 * Byte-exact under sn-2.95.3-136 with the SN assembler (as: "sn"), which adds
 * the nop retail has after each mtc1. The 24 jump tables stay in the split
 * rodata blob (D_00444100..D_00444E00): compile_units[].extern_jtbl deletes
 * the tables this TU emits and points each %hi/%lo at the blob symbol, and
 * config/jtbl_extern_words.txt keeps the 24 labelled head entries as raw
 * words.
 *
 * What the body keeps on purpose, because each one moved bytes:
 *   - `goto ret0` for every return 0 and `goto ret1` for the 22-arm join, in
 *     place of a return statement at the site. One site is the other way
 *     round: the emNo 0x23B test near the top ends in a plain `return 0`.
 *     With `goto ret0` there the compiler carries that emNo load down to the
 *     0x26A test in its own register; retail reads it through the register
 *     the other emNo tests share;
 *   - every emNo test reads self->emNo directly. The compiler then keeps one
 *     register for the value across the tests near the top and the switch at
 *     0x002663B4. A local for emNo splits that register in two;
 *   - the four byte stores written out at every arm, in the order each site
 *     needs, so the compiler merges them into retail's shared tails;
 *   - the gotos that remain go to tails the compiler shares only in that
 *     form;
 *   - a block-local `one` where retail returns the register it stored;
 *   - one local for every distance limit (distLimit) and one for every angle
 *     limit (angLimit);
 *   - EM_VEC_SUB, a local variant of a header inline.
 * Renaming a local is safe. Moving a declaration or a statement is not.
 */
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cObjBase.h"
#include "godhand/cEm00.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/capVu0.h"
typedef signed char        s8;
typedef unsigned char      u8;
typedef signed short       s16;
typedef unsigned short     u16;
typedef signed int         s32;
typedef unsigned int       u32;
typedef float              f32;
#ifndef NULL
#define NULL 0
#endif
extern s32 D_00747A84;
extern s32 D_007476B0;
extern s32 D_00747A0C;
extern u16 D_00747A50;
extern s32 irand(void);
extern s32 func_00270D00(void *a0);
extern s32 IsByte2F5Eq7_WhenByte2F4Zero_10B670(void *a0);
extern s32 func_0012C4F0(void *a0);
extern void func_0026EE40(void *a0, s32 a1, s32 a2);
extern s32 Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(void *a0);
extern f32 Turn_dest(void *from, f32 cur, void *to, f32 max);
extern s32 Obj0000_Get_Field_1560_Bit0_27DD00(void *a0);
extern s32 getItemNumInRoom(void);
extern f32 capVu0Atan2(f32 y, f32 x);
extern void ReleaseField6ECByTag564_26B1E8(void *a0);
extern s32 ObjList_findActor3D1(void *a0);
extern s32 Obj2810_GetField1560_Bit0(void *a0);
extern s32 func_00294488(void *self);
extern s32 func_00293C40(void *self, s32 a1);
extern s32 func_002937C0(void *self, void *a1);
extern s32 func_00293138(void *self);
extern s32 func_00274150(void *a0);
extern int func_00272588(void *a0);
extern s32 func_0026F1D8(void *a0);
extern s32 func_0026E7D8(void *a0);
extern s32 func_0026E588(void *a0);
extern s32 func_00268408(void *a0);
extern s32 cOmBase_countGroupsInAction211(void *a0);
extern s32 cEm00_startIdleApproach(void *a0);
extern s32 cEm00_startGotoToNearEma2(void *a0);
extern s32 cEm00_startGotoToFire(void *a0);

/* CVEC_SET_SUB of cVec.h with tmp_ zeroed in its own statement. The pointers
 * a_ and b_ then live one instruction longer, which gives retail's registers
 * at both sites ($a0, $v1, and $v0 for the address of tmp_). */
#define EM_VEC_SUB(d, a, b)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

__attribute__((section(".text.func_00262AA8")))
s32 func_00262AA8(cEm00 *self) {
    cVec d;
    f32 distLimit;
    CVEC_TEMPS;
    cEffectParam param;
    f32 diff;
    f32 anchorDist;
    f32 absDy;
    f32 angLimit;
    f32 wallTurn;
    f32 plTurn;
    s32 count;
    s32 level;
    s32 level2;
    s32 level3;
    s32 level4;
    s32 level5;
    s32 level6;
    s32 level7;
    u32 pick;
    u32 step4;
    u32 kind;
    void *plPos;
    cEm00 *ally;
    cEm00 *ally2;
    pl00 *pl;

    pl = (pl00 *)Getplayer();
    if (self->emNo == 0x279) {
        ReleaseField6ECByTag564_26B1E8(self);
    }
    if (self->slideTime > 0.0f) {
        self->mode = 0;
        self->phase = 0x13;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (func_00274150(self) != 0) {
        self->mode = 0;
        self->phase = 0x89;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (self->unk1734 > 0.0f) {
        self->mode = 0;
        self->phase = 0x89;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (func_00274F50((struct cGameObj *)self) != 0) {
        return 1;
    }
    if (cEm00_startIdleApproach(self) != 0) {
        return 1;
    }
    if (cEm00_startGotoToFire(self) != 0) {
        return 1;
    }
    if (func_0026E588(self) != 0) {
        return 1;
    }
    if (cEm00_startGotoToNearEma2(self) != 0) {
        return 1;
    }
    if (self->unk770 > 0.0f) {
        self->mode = 0;
        self->phase = 0x36;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (Getplayer()->hp <= 0) {
        return 0;
    }
    if (D_00747A84 & 0x01000000) {
        goto ret0;
    }
    if (D_005864F0.unk5B5 != 0) {
        goto ret0;
    }
    if (cEmManage_CkPlSorry(&D_005864F0) != 0) {
        if (self->emNo == 0x26A) {
            goto ret0;
        }
        if (self->playerDist < 2.25f) {
            s32 one = 1;
            self->stepArg = 1;
            self->phase = 7;
            self->step = 0;
            self->mode = 0;
            return one;
        }
        self->mode = 0;
        self->phase = 0x6C;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (self->emNo != 0x26A) {
        if ((pl->sub698 != NULL) && (self->playerDist < 16.0f)) {
            if (!(self->emFlags2 & 0x40000000) && (pl->sub698->actorId == 0x380)) {
                self->emFlags2 = self->emFlags2 | 0x40000000;
                self->stepArg = 1;
                self->phase = 0x6C;
                self->step = 0;
                self->mode = 0;
                return 1;
            }
        }
    }
    if (cEmManage_CkPlCatched(&D_005864F0) != 0) {
        goto ret0;
    }
    if (func_0026F1D8(self) != 0) {
        func_00270C78(self);
        return 1;
    }
    if ((self->emNo == 0x208) || (self->emNo == 0x22F)) {
        if ((self->fx4 != NULL) &&
            (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(self->fx4) != 0) &&
            /* fx4 is typed int in cEm00.h; this test reads it as an object */
            (capVu0MagnitudeSqXZ(&((cGameObj *)self->fx4)->pos->x, &self->pos->x) < 0.64000005f)) {
            self->phase = 0xE;
            self->step = 4;
            self->mode = 0;
            self->stepArg = 0;
            return 1;
        }
    }
    if ((self->emNo == 0x278) && (ObjList_findActor3D1(self) != 0)) {
        self->mode = 0;
        self->phase = 0x1D;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if (self->emNo == 0x211) {
        if (self->unk1730 <= 0.0f) {
            self->phase = 0x7E;
            {
                s32 one = 1;
                self->hitFlash = 3.0f;
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                return one;
            }
        }
        if (func_0026E7D8(self) != 0) {
            return 1;
        }
    }
    if ((self->emNo == 0x256) || (self->emNo == 0x27E)) {
        if (self->unk186B != 4) {
            if (self->emFlags2 & 0x04000000) {
                if (!(self->unk1750 <= 0.0f)) {
                    goto block_69;
                }
                self->emFlags = self->emFlags | 0x800000;
                self->emFlags2 = self->emFlags2 & 0xFBFFFFFF;
                self->unk174C = 1500.0f;
                switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444100 */
                case 1:
                default:
                    self->unk174C = 1500.0f;
                    break;
                case 2:
                    self->unk174C = 1200.0f;
                    break;
                case 3:
                    self->unk174C = 900.0f;
                    break;
                case 4:
                    self->unk174C = 900.0f;
                    break;
                case 5:
                    self->unk174C = 600.0f;
                }
                {
                    s32 one = 1;
                    self->unk1750 = 0.0f;
                    self->phase = 0x8E;
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    return one;
                }
            }
            if (!(self->unk174C <= 0.0f)) {
                goto block_70;
            }
            if (!((self->hpMax / 2) >= self->hp) && (self->emNo != 0x27E)) {
                goto block_70;
            }
            if ((D_005CB010 != 0) && (self->playerDist < 16.0f)) {
                goto block_70;
            }
            self->emFlags2 = self->emFlags2 | 0x04000000;
            self->emFlags = self->emFlags | 0x800000;
            self->unk174C = 0.0f;
            self->unk1750 = 450.0f;
            switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444120 */
            case 1:
                self->unk1750 = 450.0f;
                break;
            case 2:
                self->unk1750 = 450.0f;
                break;
            case 3:
                self->unk1750 = 450.0f;
                break;
            case 4:
                self->unk1750 = 450.0f;
                break;
            case 5:
            default:
                self->unk1750 = 450.0f;
            }
            self->mode = 0;
            self->phase = 0x8D;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
block_69:;
    }
block_70:
    if (self->emNo == 0x265) {
        if (!((self->hpMax / 2) < self->hp) && (self->unk744 == 0) && !(self->emFlags2 & 0x20000000) && (self->unk1764 <= 0.0f)) {
            self->mode = 0;
            self->phase = 0x9B;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
    }
    if (func_00268408(self) != 0) {
        return 1;
    }
    if ((self->playerDist < 25.0f) && ((D_007476B0 & 7) == (self->unk17D0 & 7)) && (func_00272588(self) != 0)) {
        return 1;
    }
    if ((self->emFlags & 2) && (self->playerDist < 49.0f) && (cEmManage_CkPlBombHit(&D_005864F0) != 0)) {
        self->mode = 0;
        self->phase = 0x6C;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    }
    if ((self->emNo == 0x23B) && (self->idleTimer > 0.0f)) {
        return 0;
    }
    if (self->unk1864 != 0) {
        goto ret0;
    }
    if (self->unk16DC != 0) {
        goto ret0;
    }
    if (D_005864F0.slotWait > 0) {
        goto ret0;
    }
    if ((self->unk16EC == 0) && (D_005864F0.unk510 > 0)) {
        goto ret0;
    }
    if (!(self->emFlags & 0x200000)) {
        goto ret0;
    }
    if ((self->emNo ^ 0x26A) != 0) {
        diff = self->pos->y - Getplayer()->pos->y;
        absDy = (diff < 0.0f) ? -diff : diff;
        if (absDy > 1.5f) {
            goto ret0;
        }
    }
    wallTurn = Turn_dest(self->pos, self->rot.y, &self->wallPoint, 3.1415927f);
    if (wallTurn < 0.0f) {
        wallTurn = -wallTurn;
    }
    switch (self->emNo) { /* jump table D_00444140 */
    case 0x209:
    case 0x20A:
    case 0x20B:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x218:
    case 0x21C:
    case 0x225:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x24D:
    case 0x24F:
    case 0x252:
    case 0x25A:
    case 0x278:
    case 0x279:
        if (!(wallTurn > 2.3561945f)) {
            break;
        }
        if (!(self->playerDist < 6.25f)) {
            break;
        }
        self->mode = 0;
        self->phase = 0x44;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x21F:
        if (self->emFlags2 & 0x100000) {
            break;
        }
        if (!(wallTurn > 2.3561945f)) {
            break;
        }
        if (!(self->playerDist < 6.25f)) {
            break;
        }
        self->mode = 0;
        self->phase = 0x44;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x264:
        if (self->idleTimer > 0.0f) {
            break;
        }
        if (!(wallTurn > 0.5235988f)) {
            break;
        }
        if (!(self->playerDist < 25.0f)) {
            break;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->phase = 0x44;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (self->subA == NULL) {
            self->mode = 0;
            self->phase = 0x44;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (Obj0000_Get_Field_1560_Bit0_27DD00(self->subA) != 0) {
            self->mode = 0;
            self->phase = 0x44;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->phase = 0x45;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x265:
        if (self->idleTimer > 0.0f) {
            break;
        }
        if (self->emFlags2 & 0x20000000) {
            if (!(wallTurn > 0.5235988f)) {
                break;
            }
            if (!(self->playerDist < 25.0f)) {
                break;
            }
            if (!(self->playerDist < 12.25f)) {
                break;
            }
            self->stepArg = 0;
            self->phase = 0x9E;
            self->mode = 0;
            self->step = 0;
            self->emFlags = self->emFlags | 0x800000;
            return 1;
        }
        if (!(wallTurn > 0.5235988f)) {
            break;
        }
        if (!(self->playerDist < 25.0f)) {
            break;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->phase = 0x44;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->phase = 0x2F;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20F:
    case 0x210:
    case 0x211:
    case 0x212:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x216:
    case 0x217:
    case 0x219:
    case 0x21A:
    case 0x21B:
    case 0x21D:
    case 0x21E:
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
    case 0x224:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x230:
    case 0x231:
    case 0x232:
    case 0x233:
    case 0x234:
    case 0x235:
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23A:
    case 0x23B:
    case 0x23C:
    case 0x23D:
    case 0x23E:
    case 0x23F:
    case 0x240:
    case 0x241:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x248:
    case 0x249:
    case 0x24A:
    case 0x24B:
    case 0x24C:
    case 0x24E:
    case 0x250:
    case 0x251:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x256:
    case 0x257:
    case 0x258:
    case 0x259:
    case 0x25B:
    case 0x25C:
    case 0x25D:
    case 0x25E:
    case 0x25F:
    case 0x260:
    case 0x261:
    case 0x262:
    case 0x263:
    case 0x266:
    case 0x267:
    case 0x268:
    case 0x269:
    case 0x26A:
    case 0x26B:
    case 0x26C:
    case 0x26D:
    case 0x26E:
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
    case 0x277:
    default:
        break;
    }
    if (func_00268068(self, 0) != 0) {
        return 1;
    }
    if (self->emNo != 0x26A) {
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444310 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 1.0471976f;
            break;
        case 3:
            angLimit = 1.2217305f;
            break;
        case 4:
            angLimit = 1.5707964f;
            break;
        case 5:
            angLimit = 2.3561945f;
        }
        if (angLimit < wallTurn) {
            goto ret0;
        }
    }
    plPos = Getplayer()->pos;
    plTurn = Turn_dest(plPos, Getplayer()->rot.y, self->pos, 3.1415927f);
    if (plTurn < 0.0f) {
        plTurn = -plTurn;
    }
    switch (self->emNo) { /* jump table D_00444330 */
    case 0x209:
    case 0x20A:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x20F:
    case 0x210:
    case 0x211:
    case 0x212:
    case 0x216:
    case 0x218:
    case 0x219:
    case 0x21A:
    case 0x21B:
    case 0x21D:
    case 0x21E:
    case 0x21F:
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x230:
    case 0x231:
    case 0x232:
    case 0x233:
    case 0x234:
    case 0x235:
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23A:
    case 0x23B:
    case 0x23C:
    case 0x23D:
    case 0x23E:
    case 0x23F:
    case 0x240:
    case 0x241:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x248:
    case 0x249:
    case 0x24A:
    case 0x24B:
    case 0x24C:
    case 0x24D:
    case 0x24E:
    case 0x24F:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x257:
    case 0x258:
    case 0x259:
    case 0x25A:
    case 0x25B:
    case 0x25C:
    case 0x25D:
    case 0x25E:
    case 0x25F:
    case 0x261:
    case 0x262:
    case 0x263:
    case 0x266:
    case 0x267:
    case 0x268:
    case 0x269:
    case 0x26B:
    case 0x26C:
    case 0x26D:
    case 0x26E:
    case 0x26F:
    case 0x277:
    case 0x27A:
    case 0x27B:
    case 0x27C:
    case 0x27D:
    default:
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444510 */
        case 1:
        default:
            angLimit = 1.0471976f;
            break;
        case 2:
            angLimit = 1.5707964f;
            break;
        case 3:
        case 4:
            angLimit = 2.3561945f;
            break;
        case 5:
            angLimit = 3.1415927f;
        }
        if (angLimit < plTurn) {
            if ((D_00747A0C == 0) && (cCoreSave_getGameLevel(&D_00569B70) < 3)) {
                goto ret0;
            }
            diff = self->unk171C - self->speedRate;
            self->unk171C = diff;
            if (!(diff > 0.0f)) {
                break;
            }
            goto ret0;
        }
        self->unk171C = (cCoreSave_getGameLevel(&D_00569B70) < 3) ? 600.0f : 300.0f;
    case 0x208:
    case 0x20B:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x21C:
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
    case 0x27E:
        break;
    }
    if (self->unk6EC != 0) {
        switch (self->emNo) { /* jump table D_00444530 */
        case 0x227:
        case 0x228:
        case 0x229:
        case 0x22A:
        case 0x22B:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x23A:
        case 0x24A:
        case 0x24B:
        case 0x25A:
            if (!(self->playerDist < 20.25f)) {
                if (self->playerDist < 9.0f) goto T47;
                goto ret0;
            }
            if (!(irand() & 1)) {
                goto block_160;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        case 0x230:
        case 0x231:
        case 0x232:
        case 0x233:
        case 0x234:
        case 0x235:
        case 0x236:
        case 0x237:
        case 0x238:
        case 0x239:
        case 0x23B:
        case 0x23C:
        case 0x23D:
        case 0x23E:
        case 0x23F:
        case 0x240:
        case 0x241:
        case 0x242:
        case 0x243:
        case 0x244:
        case 0x245:
        case 0x246:
        case 0x247:
        case 0x248:
        case 0x249:
        case 0x24C:
        case 0x24D:
        case 0x24E:
        case 0x24F:
        case 0x250:
        case 0x251:
        case 0x252:
        case 0x253:
        case 0x254:
        case 0x255:
        case 0x256:
        case 0x257:
        case 0x258:
        case 0x259:
        default:
            if (!(self->playerDist < 20.25f)) {
                if (self->playerDist < 9.0f) goto T47;
                goto ret0;
            }
            if (irand() & 7) {
                if (self->playerDist < 9.0f) goto T47;
                goto ret0;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
T47:
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x47;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
block_160:
        if (self->playerDist < 9.0f) goto T47;
        goto ret0;
    }
    switch (self->emNo) { /* jump table D_00444600 */
    case 0x202:
    case 0x203:
    case 0x216:
    case 0x21A:
    case 0x21B:
    case 0x21C:
    case 0x21D:
    case 0x21E:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x248:
    case 0x24C:
    case 0x25A:
        if (self->emFlags & 0x80000) {
            break;
        }
        if (self->unk16EC > 0) {
            break;
        }
        { s16 mx = self->hpMax; s16 hp = self->hp; if (hp >= mx / 3) goto block_172; }
        if (!(self->playerDist > 16.0f)) {
            break;
        }
        if (!(self->playerDist < 64.0f)) {
            break;
        }
        VU0_LQC2(4, (cVec *)self->pos, 0);
        VU0_SQC2_MEM(4, &d, 0);
        /* upcast: cEm00 derives from cObj through cEmBase; skip takes the base. */
        if (func_00291010(&D_005864F0, &d, self->rot.y, 8.0f, 3.1415927f, (struct cObj *)self,
                          0, 0) != NULL) {
            break;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->emFlags = self->emFlags | 0x80000;
        self->phase = 0x43;
        func_0026EE40(self, 0, 0x1E);
        self->unk16E0 = 0x12C;
        return 1;
    case 0x204:
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x208:
    case 0x209:
    case 0x20A:
    case 0x20B:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x20F:
    case 0x210:
    case 0x211:
    case 0x212:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x218:
    case 0x219:
    case 0x21F:
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x230:
    case 0x231:
    case 0x232:
    case 0x233:
    case 0x234:
    case 0x235:
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23A:
    case 0x23B:
    case 0x23C:
    case 0x23D:
    case 0x23E:
    case 0x23F:
    case 0x240:
    case 0x241:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x249:
    case 0x24A:
    case 0x24B:
    case 0x24D:
    case 0x24E:
    case 0x24F:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x256:
    case 0x257:
    case 0x258:
    case 0x259:
        break;
    }
block_172:
    switch (self->emNo) { /* jump table D_00444770 */
    case 0x200:
    case 0x201:
    case 0x204:
    case 0x214:
    case 0x215:
    case 0x227:
    case 0x228:
    case 0x22B:
    case 0x23A:
    case 0x23B:
    case 0x240:
    case 0x24A:
        if ((self->emNo == 0x215) && (self->idleTimer <= 0.0f)) {
            self->idleTimer = 900.0f;
            switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444970 */
            case 1:
                func_00294968(&D_005864F0, 210.0f);
                goto block_180;
            case 2:
                func_00294968(&D_005864F0, 210.0f);
                goto block_180;
            case 3:
                func_00294968(&D_005864F0, 210.0f);
                goto block_180;
            case 4:
            default:
                func_00294968(&D_005864F0, 210.0f);
                goto block_180;
            case 5:
                func_00294968(&D_005864F0, 300.0f);
            }
        }
block_180:
        if (!((u32) (self->emNo - 0x214) >= 2U) && !(cCoreSave_getGameLevel(&D_00569B70) < 2) && (func_00294970(&D_005864F0) != 0)) {
            if (self->playerDist < 9.0f) {
                s32 one = 1;
                self->stepArg = 1;
                self->phase = 0xA;
                self->step = 0;
                self->mode = 0;
                return one;
            }
            {
                s32 one = 1;
                if (!(self->playerDist < 25.0f)) {
                    goto ret0;
                }
                self->stepArg = one;
                self->phase = 0x17;
                self->step = 0;
                self->mode = 0;
                return one;
            }
        }
        if ((self->emNo == 0x214) && (self->idleTimer <= 0.0f) && (func_00293138(&D_005864F0) != 0)) {
            self->idleTimer = 900.0f;
            return 1;
        }
        if (func_0012C4F0(pl) != 0) {
            if (self->emNo != 0x215) {
                goto block_196;
            }
            if (!(self->playerDist > 6.25f)) {
                goto block_197;
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        }
block_196:
block_197:
        level = cCoreSave_getGameLevel(&D_00569B70);
        if (level != 1) {
            if (!(level <= 0)) {
                if (!(level >= 6)) {
                    if ((self->playerDist > 9.0f) && (self->playerDist < 25.0f) && (self->unk16E0 == 0)) {
                        CVEC_ZERO(d);
                        EM_VEC_SUB(d, (cVec *)Getplayer()->pos, (cVec *)self->pos);

                        {
                            f32 dz = d.z;
                            f32 dx = d.x;
                            f32 yaw = capVu0Atan2(dx, dz);
                            VU0_LQC2(4, (cVec *)self->pos, 0);
                            VU0_SQC2_MEM(4, &ret_, 0);
                            /* upcast: cEm00 derives from cObj via cEmBase; skip takes the base. */
                            ally = func_00291010(&D_005864F0, &ret_, yaw, 1.5f, 0.5235988f,
                                                 (struct cObj *)self, 0, 0);
                        }
                        self->unk17A0 = ally;
                        if ((ally != NULL) && (ally->mode == 0) && (ally->actorId == self->actorId)) {
                            if (ally->emNo != 0x21F) {
                                if (!(ally->emNo >= 0x220)) {
                                    if (ally->emNo < 0x205) {
                                        goto block_223;
                                    }
                                    if (ally->emNo < 0x20A) {
                                        goto block_224;
                                    }
                                    if (ally->emNo >= 0x212) {
                                        goto block_222;
                                    }
                                    if (ally->emNo < 0x20F) {
                                        goto block_223;
                                    }
                                    goto block_224;
                                }
                                if (ally->emNo == 0x241) {
                                    goto block_224;
                                }
                                if (!(ally->emNo < 0x242)) {
                                    if (ally->emNo >= 0x275) {
                                        goto block_222;
                                    }
                                    if (ally->emNo < 0x270) {
                                        goto block_223;
                                    }
                                    goto block_224;
                                }
                                if (ally->emNo == 0x224) {
                                    goto block_224;
                                }
                                if (ally->emNo == 0x226) {
                                    goto block_225;
                                }
block_222:
block_223:
                                self->mode = 0;
                                self->step = 0;
                                self->stepArg = 0;
                                self->unk16E0 = 0x12C;
                                self->phase = 0x42;
                                func_0026EE40(self, 0, 0x1E);
                                return 1;
                            }
                        }
block_224:;
                    }
                }
            }
        }
block_225:
        if (!(cCoreSave_getGameLevel(&D_00569B70) < 2)) {
            switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444990 */
            case 1:
            default:
                angLimit = 0.5235988f;
                break;
            case 2:
                angLimit = 0.7853982f;
                break;
            case 3:
            case 4:
                angLimit = 1.0471976f;
                break;
            case 5:
                angLimit = 1.5707964f;
            }
            if (self->unk768 < angLimit) {
                if (self->emNo == 0x22B) {
                    goto block_244;
                }
                if (!(self->emNo >= 0x22C)) {
                    if (self->emNo == 0x228) {
                        goto block_250;
                    }
                    goto block_258;
                }
                if (self->emNo == 0x23A) {
                    goto block_244;
                }
                if (self->emNo != 0x24A) {
                    goto block_258;
block_244:
                    if (!(self->playerDist > 9.0f)) {
                        goto block_258;
                    }
                    if (!(self->playerDist < 16.0f)) {
                        goto block_258;
                    }
                    self->unk16E0 = 0x12C;
                    self->phase = 0x17;
                    self->step = 0;
                    self->stepArg = 0;
                    self->mode = 0;
                    return 1;
                }
                if (!(self->playerDist > 16.0f)) {
                    goto block_258;
                }
                if (!(self->playerDist < 25.0f)) {
                    goto block_258;
                }
                self->unk16E0 = 0x12C;
                self->phase = 0x17;
                self->step = 0;
                self->stepArg = 0;
                self->mode = 0;
                return 1;
block_250:
                if (self->unk16E0 == 0) {
                    if (irand() & 1) {
                        if (!(self->playerDist > 9.0f)) {
                            goto block_258;
                        }
                        if (!(self->playerDist < 16.0f)) {
                            goto block_258;
                        }
                        self->unk16E0 = 0x12C;
                        self->phase = 0x17;
                        self->step = 0;
                        self->stepArg = 0;
                        self->mode = 0;
                        return 1;
                    }
                    self->unk16E0 = 0x1E;
                }
            }
        }
block_258:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(irand() & 7) && (func_00270D00(self) != 0)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        switch (self->emNo) { /* jump table D_004449B0 */
        case 0x204:
        case 0x227:
        case 0x228:
        case 0x22B:
        case 0x23A:
        case 0x243:
        case 0x244:
        case 0x24A:
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        case 0x205:
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x209:
        case 0x20A:
        case 0x20B:
        case 0x20C:
        case 0x20D:
        case 0x20E:
        case 0x20F:
        case 0x210:
        case 0x211:
        case 0x212:
        case 0x213:
        case 0x214:
        case 0x215:
        case 0x216:
        case 0x217:
        case 0x218:
        case 0x219:
        case 0x21A:
        case 0x21B:
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x21F:
        case 0x220:
        case 0x221:
        case 0x222:
        case 0x223:
        case 0x224:
        case 0x225:
        case 0x226:
        case 0x229:
        case 0x22A:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x230:
        case 0x231:
        case 0x232:
        case 0x233:
        case 0x234:
        case 0x235:
        case 0x236:
        case 0x237:
        case 0x238:
        case 0x239:
        case 0x23B:
        case 0x23C:
        case 0x23D:
        case 0x23E:
        case 0x23F:
        case 0x240:
        case 0x241:
        case 0x242:
        case 0x245:
        case 0x246:
        case 0x247:
        case 0x248:
        case 0x249:
        default:
            if (self->emNo == 0x214) {
                if (!(irand() & 3)) {
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x16;
                    func_0026EE40(self, 0x64, 0x1E);
                    return 1;
                }
                ;
            }
            if (self->emNo != 0x215) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (irand() & 3) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
    case 0x25B:
        if (!(cCoreSave_getGameLevel(&D_00569B70) < 2)) {
            switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444AD0 */
            case 1:
            default:
                angLimit = 0.5235988f;
                break;
            case 2:
                angLimit = 0.7853982f;
                break;
            case 3:
            case 4:
                angLimit = 1.0471976f;
                break;
            case 5:
                angLimit = 1.5707964f;
            }
            if (self->unk768 < angLimit) {
                if ((self->playerDist > 9.0f) && (self->playerDist < 16.0f)) {
                    self->unk16E0 = 0x12C;
                    self->phase = 0x17;
                    self->step = 0;
                    self->stepArg = 0;
                    self->mode = 0;
                    return 1;
                }
            }
        }
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x16;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x242:
    case 0x243:
    case 0x244:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 6.25f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (((irand() % 12U) == 0) && (func_00270D00(self) != 0)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->emNo >= 0x245)) {
            if (self->emNo < 0x243) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (!(irand() & 3) && (func_00270D00(self) != 0)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x202:
    case 0x203:
    case 0x216:
    case 0x229:
    case 0x22A:
    case 0x24B:
        level2 = cCoreSave_getGameLevel(&D_00569B70);
        if (level2 != 1) {
            if (!(level2 <= 0)) {
                if (!(level2 >= 6) && (self->playerDist < 4.0f) && (self->unk16E0 == 0) && !(irand() & 1)) {
                    if (self->groundKind != 5) {
                        if (!(self->groundKind >= 6U)) {
                            if (self->groundKind == 1) {
                                goto block_314;
                            }
                            goto block_316;
                        }
                        if (self->groundKind >= 0xAU) {
                            goto block_315;
                        }
                        if (self->groundKind < 8U) {
                            goto block_316;
                        }
                    }
block_314:
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x18;
                    func_0026EE40(self, 0, 0x1E);
                    self->unk16E0 = 0x12C;
                    return 1;
                }
            }
        }
block_315:
block_316:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if (!(irand() & 7) && (func_00270D00(self) != 0)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (!(self->emNo >= 0x22B)) {
                if (self->emNo >= 0x229) {
                    goto block_331;
                }
                if (self->emNo == 0x213) {
                    goto block_331;
                }
                if (self->emNo == 0x217) {
                    goto block_331;
                }
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (self->emNo != 0x256) {
                if (!(self->emNo >= 0x257)) {
                    if (self->emNo == 0x24B) {
                        goto block_331;
                    }
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x15;
                    func_0026EE40(self, 0x64, 0x1E);
                    return 1;
                }
                if (self->emNo != 0x27E) {
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x15;
                    func_0026EE40(self, 0x64, 0x1E);
                    return 1;
                }
            }
block_331:
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            break;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444AF0 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            break;
        }
        if (self->emNo < 0x229) {
            break;
        }
        if (!(self->emNo < 0x22B) && (self->emNo != 0x24B)) {
            break;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x213:
    case 0x217:
        level3 = cCoreSave_getGameLevel(&D_00569B70);
        if (level3 != 1) {
            if (!(level3 <= 0)) {
                if (!(level3 >= 6)) {
                    if ((self->playerDist > 9.0f) && (self->playerDist < 25.0f) && (self->unk16E0 == 0)) {
                        CVEC_ZERO(d);
                        EM_VEC_SUB(d, (cVec *)Getplayer()->pos, (cVec *)self->pos);

                        {
                            f32 dz = d.z;
                            f32 dx = d.x;
                            f32 yaw = capVu0Atan2(dx, dz);
                            VU0_LQC2(4, (cVec *)self->pos, 0);
                            VU0_SQC2_MEM(4, &ret_, 0);
                            /* upcast: cEm00 derives from cObj via cEmBase; skip takes the base. */
                            ally2 = func_00291010(&D_005864F0, &ret_, yaw, 1.5f, 0.5235988f,
                                                  (struct cObj *)self, 0, 0);
                        }
                        self->unk17A0 = ally2;
                        if ((ally2 != NULL) && (ally2->mode == 0) && (ally2->actorId == self->actorId)) {
                            if (ally2->emNo != 0x21F) {
                                if (!(ally2->emNo >= 0x220)) {
                                    if (ally2->emNo < 0x205) {
                                        goto block_373;
                                    }
                                    if (ally2->emNo < 0x20A) {
                                        goto block_374;
                                    }
                                    if (ally2->emNo >= 0x212) {
                                        goto block_372;
                                    }
                                    if (ally2->emNo < 0x20F) {
                                        goto block_373;
                                    }
                                    goto block_374;
                                }
                                if (ally2->emNo == 0x241) {
                                    goto block_374;
                                }
                                if (!(ally2->emNo < 0x242)) {
                                    if (ally2->emNo >= 0x275) {
                                        goto block_372;
                                    }
                                    if (ally2->emNo < 0x270) {
                                        goto block_373;
                                    }
                                    goto block_374;
                                }
                                if (ally2->emNo == 0x224) {
                                    goto block_374;
                                }
                                if (ally2->emNo == 0x226) {
                                    goto block_374;
                                }
block_372:
block_373:
                                self->mode = 0;
                                self->step = 0;
                                self->stepArg = 0;
                                self->unk16E0 = 0x12C;
                                self->phase = 0x42;
                                func_0026EE40(self, 0, 0x1E);
                                return 1;
                            }
                        }
                    }
                }
            }
        }
block_374:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(irand() & 7) && (func_00270D00(self) != 0)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (self->emNo != 0x213) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x276:
        distLimit = 25.0f;
        if (!(self->playerDist < distLimit)) {
            goto block_388;
        }
        if (!(self->emFlags2 & 0x200)) {
            goto block_388;
        }
        if (!(self->emFlags2 & 0x100) && !(irand() & 1)) {
            goto block_388;
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
    case 0x275:
block_388:
        if (self->emFlags2 & 0x10000) {
            self->mode = 0;
            self->phase = 0x8A;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (!(self->unk1869 > 0)) {
            self->mode = 0;
            self->phase = 0x8A;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if (!((self->hpMax / 2) < self->hp) && (irand() & 1) && !(self->emFlags2 & 0x10380)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (!(self->playerDist < 6.25f)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (irand() & 3) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (func_00273C38((struct cGameObj *)self) != 0) {
                s32 one = 1;
                self->stepArg = 1;
                self->phase = 0xA;
                self->step = 0;
                self->mode = 0;
                return one;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (!(self->emFlags2 & 0x100) || !(self->unk1869 > 0)) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        break;
    case 0x250:
    case 0x251:
        if (!(self->playerDist < 9.0f)) {
            break;
        }
        if (((irand() % 3U) == 0) && (self->unk16E0 == 0) && (irand() & 1)) {
            if ((self->emNo == 0x251) && (irand() & 3)) {
                self->mode = 0;
                self->phase = 0x22;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x21;
            func_0026EE40(self, 0x64, 0x1E);
            self->unk16E0 = 0x12C;
            return 1;
        }
        if ((irand() & 7) && (func_0012C4F0(pl) == 0)) {
            if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                goto block_421;
            }
            if (!(irand() & 1)) {
                goto block_421;
            }
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
block_421:
        if ((irand() % 3U) == 1) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x260:
        if (!(self->playerDist < 20.25f)) {
            break;
        }
        if ((irand() % 5U) == 3) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if ((irand() % 5U) == 3) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x22;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x264:
        if (self->idleTimer > 0.0f) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if ((irand() % 3U) != 0) {
            self->mode = 0;
            self->phase = 0x15;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->phase = 0x4B;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->phase = 0x15;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x265:
        if (self->idleTimer > 0.0f) {
            break;
        }
        if (!(self->playerDist < 9.0f)) {
            break;
        }
        if (self->emFlags2 & 0x20000000) {
            if (!(irand() & 3) && (func_00270D00(self) != 0)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (irand() & 3) {
                self->mode = 0;
                self->phase = 0x15;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            self->mode = 0;
            self->phase = 0x23;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (!(irand() & 3)) {
            self->mode = 0;
            self->phase = 0x23;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if ((irand() % 5U) == 3) {
            self->mode = 0;
            self->phase = 0x2F;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->phase = 0x15;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20A:
    case 0x245:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (irand() & 7) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x20D:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(irand() & 7) && (func_00270D00(self) != 0)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (irand() & 7) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->phase = 0x25;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x218:
    case 0x246:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 6.25f;
        }
        if (self->playerDist < distLimit) {
            if ((irand() & 7) && (func_0012C4F0(pl) == 0)) {
                if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                    goto block_465;
                }
                if (!(irand() & 1)) {
                    goto block_465;
                }
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
block_465:
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444B10 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->phase = 0x16;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x247:
        distLimit = 12.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 9.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(irand() & 3) && (func_00270D00(self) != 0)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if ((irand() & 1) || self->playerDist > 9.0f) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        } else {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
    case 0x278:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 6.25f;
        }
        if (self->playerDist < distLimit) {
            if (((irand() % 3U) != 0) && (func_0012C4F0(pl) == 0)) {
                if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x15;
                    func_0026EE40(self, 0x64, 0x1E);
                    return 1;
                }
                if (!(irand() & 1)) {
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    self->phase = 0x15;
                    func_0026EE40(self, 0x64, 0x1E);
                    return 1;
                }
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if ((irand() % 6U) != 0) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x279:
        distLimit = 9.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 6.25f;
        }
        if (self->playerDist < distLimit) {
            if (((irand() % 6U) != 0) && (func_0012C4F0(pl) == 0)) {
                if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                    goto block_510;
                }
                if (!(irand() & 1)) {
                    goto block_510;
                }
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
block_510:
            if ((irand() % 3U) == 0) {
                self->mode = 0;
                self->phase = 0x4A;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            if (irand() & 1) {
                self->mode = 0;
                self->phase = 0x16;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 20.25f)) {
            break;
        }
        if ((irand() % 6U) != 0) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20C:
    case 0x24F:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if (irand() & 7) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x4B;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444B30 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            break;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            break;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20E:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if (irand() & 1) {
                self->mode = 0;
                self->phase = 0x28;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (func_00294A78(&D_005864F0) != 0) {
            break;
        }
        D_005864F0.unk541 = -0x6A;
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444B50 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            break;
        }
        if (!(irand() & 1)) {
            self->mode = 0;
            self->phase = 0x27;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
        self->mode = 0;
        self->phase = 0x27;
        self->step = 0;
        self->stepArg = 0;
        goto ret1;
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20B:
        distLimit = 6.25f;
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x16;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x21A:
    case 0x21B:
    case 0x21D:
    case 0x21E:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x248:
    case 0x249:
    case 0x24C:
    case 0x24E:
    case 0x25A:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(self->emNo < 0x22C)) {
            if (!(self->emNo < 0x230) && (self->emNo != 0x25A)) {
                goto block_566;
            }
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        }
block_566:
        if ((irand() & 7) && (func_0012C4F0(pl) == 0)) {
            if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            if (!(irand() & 1)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x15;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x225:
    case 0x24D:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (self->emNo != 0x225) {
            break;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444B70 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            break;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            break;
        }
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x21C:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (!(irand() & 3)) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (self->weapon366 == 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if ((irand() % 3U) == 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x252:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(pl) != 0) {
            self->mode = 0;
            self->phase = 0x15;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if ((irand() & 7) && (func_0012C4F0(pl) == 0)) {
            if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                goto block_610;
            }
            if (!(irand() & 1)) {
                goto block_610;
            }
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x4B;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
block_610:
        if (!(irand() & 7)) {
            self->stepArg = 0;
            self->phase = 0x33;
            self->mode = 0;
            self->step = 0;
            self->emFlags = self->emFlags | 0x800000;
            return 1;
        }
        if (!(irand() & 7)) {
            self->stepArg = 0;
            self->phase = 0x45;
            self->mode = 0;
            self->step = 0;
            self->emFlags = self->emFlags | 0x800000;
            return 1;
        }
        if (self->mode == 1) {
            if (irand() & 1) {
                self->stepArg = 0;
                self->phase = 0x33;
                self->mode = 0;
                self->step = 0;
                self->emFlags = self->emFlags | 0x800000;
                return 1;
            }
            self->stepArg = 0;
            self->phase = 0x45;
            self->mode = 0;
            self->step = 0;
            self->emFlags = self->emFlags | 0x800000;
            return 1;
        }
        if (!(irand() & 7)) {
            self->mode = 0;
            self->phase = 0x2C;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x205:
    case 0x207:
    case 0x208:
    case 0x224:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if ((self->emNo == 0x208) && (self->idleTimer <= 0.0f) && !(irand() & 3)) {
            self->phase = 0x2D;
            self->idleTimer = 300.0f;
            self->step = 0;
            self->stepArg = 0;
            self->mode = 0;
            return 1;
        }
        if (!(irand() & 3)) {
            s32 one = 1;
            self->stepArg = 1;
            self->phase = 0xA;
            self->step = 0;
            self->mode = 0;
            return one;
        }
        if ((self->fx4 != NULL) && (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(self->fx4) != 0)) {
            self->mode = 0;
            self->phase = 0x2B;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (!(irand() & 1)) {
            self->phase = 0x15;
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->phase = 0x2B;
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
        }
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x206:
        distLimit = 16.0f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 12.25f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x241:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (irand() & 3) {
            if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                goto block_650;
            }
            if (!(irand() & 1)) {
                goto block_650;
            }
        }
        if (func_00270D00(self) != 0) {
            self->mode = 0;
            self->phase = 0x4B;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
block_650:
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x209:
        distLimit = 20.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 16.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x21F:
        distLimit = 20.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 16.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        if (self->emFlags2 & 0x100000) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x212:
    case 0x219:
    case 0x230:
    case 0x231:
    case 0x232:
    case 0x233:
    case 0x234:
    case 0x235:
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23C:
    case 0x23D:
    case 0x23E:
    case 0x23F:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x257:
    case 0x258:
    case 0x259:
    case 0x25C:
    case 0x25D:
    case 0x25E:
    case 0x25F:
    case 0x261:
    case 0x262:
    case 0x263:
    case 0x266:
    case 0x267:
    case 0x268:
    case 0x269:
    case 0x26B:
    case 0x26C:
    case 0x26D:
    case 0x26E:
    case 0x26F:
    case 0x277:
    case 0x27A:
    case 0x27B:
    case 0x27C:
    case 0x27D:
    default:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (!(self->playerDist < distLimit)) {
            break;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x20F:
        if (!(self->playerDist < 20.25f)) {
            break;
        }
        if ((self->unk1714 > 0.0f) || (irand() & 1)) {
            if (self->playerDist > 6.25f) {
                if (func_00270D00(self) == 0) {
                    break;
                }
                if (irand() & 1) {
                    self->mode = 0;
                    self->phase = 0x4B;
                    self->step = 0;
                    self->stepArg = 0;
                    goto ret1;
                }
                self->mode = 0;
                self->phase = 0x63;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
                self->mode = 0;
                self->phase = 0x4B;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            }
            if (irand() & 1) {
                self->mode = 0;
                self->phase = 0x15;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            {
                s32 one = 1;
                self->stepArg = 1;
                self->phase = 0xA;
                self->step = 0;
                self->mode = 0;
                return one;
            }
        }
        if (irand() & 1) {
            self->stepArg = 1;
            self->step = 0;
            self->phase = 0xA;
            self->mode = 0;
            goto ret1;
        }
        self->mode = 0;
        self->phase = 0x34;
        self->step = 0;
        self->stepArg = 0;
        goto ret1;
    case 0x210:
    case 0x226:
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (!(irand() & 1)) {
            goto ret1;
        }
        self->mode = 0;
        self->phase = 0x15;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x211:
        if (!(cOmBase_countGroupsInAction211(self) >= 2) && (getItemNumInRoom() < 0xAU)) {
            self->mode = 0;
            self->phase = 0x84;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (func_00273960(self, 6.0f) != 0) {
            return 1;
        }
        {
            s32 one = 1;
            self->stepArg = 1;
            self->phase = 0xA;
            self->step = 0;
            self->mode = 0;
            return one;
        }
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        if ((irand() & 1) || (self->unk186B == 3)) {
            if (irand() & 1) {
                if (func_00294488(&D_005864F0) != 0) {
                    return 1;
                }
                goto block_696;
            }
            if (func_00293C40(&D_005864F0, 0) != 0) {
                return 1;
            }
        } else if (func_00293C40(&D_005864F0, 1) != 0) {
            return 1;
        }
block_696:
        if (func_002937C0(&D_005864F0, self) != 0) {
            return 1;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444B90 */
        case 1:
        default:
            kind = 1;
            break;
        case 2:
            kind = 2;
            break;
        case 3:
            kind = 3;
            break;
        case 4:
            kind = 4;
            break;
        case 5:
            kind = 5;
        }
        if (!((u32) self->unk16D8 >= kind) && (self->playerDist > 9.0f)) {
            self->mode = 0;
            self->phase = 0x37;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (!(self->playerDist < 6.25f)) {
            break;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->phase = 0x15;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        {
            s32 one = 1;
            self->stepArg = one;
            self->step = 0;
            self->phase = 0xA;
            self->mode = 0;
            return one;
        }
    case 0x220:
    case 0x222:
        if (!(self->playerDist < 9.0f)) {
            break;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) >= 2 && (irand() % 5U) == 3) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x16;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        } else {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
    case 0x221:
        if (!(self->playerDist < 9.0f)) {
            break;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x15;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x223:
        distLimit = 9.0f;
        if (self->weapon36D == 0) {
            distLimit = 2.25f;
        }
        if (self->playerDist < distLimit) {
            if (((irand() % 3U) == 0) && (func_00270D00(self) != 0)) {
                self->mode = 0;
                self->phase = 0x4B;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            if (self->weapon36D != 0) {
                self->phase = 0x16;
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
            } else {
                if (((irand() % 3U) == 0) && (func_00270D00(self) != 0)) {
                    self->mode = 0;
                    self->phase = 0x4B;
                    self->step = 0;
                    self->stepArg = 0;
                    return 1;
                }
                if (self->weapon36D != 0) {
                    self->phase = 0x16;
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                } else if (irand() & 1) {
                    self->phase = 0x16;
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                } else {
                    self->phase = 0x15;
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                }
            }
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (self->weapon36D == 0) {
            break;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (!(irand() & 1) || self->unk16E0 > 0) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
        self->phase = 0x24;
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->unk16E0 = 0x12C;
        goto ret1;
    case 0x256:
    case 0x27E:
        distLimit = 6.25f;
        if (!(cCoreSave_getGameLevel(&D_00569B70) >= 2)) {
            distLimit = 4.0f;
        }
        if (self->playerDist < distLimit) {
            if ((irand() & 3) && (func_0012C4F0(pl) == 0)) {
                if (IsByte2F5Eq7_WhenByte2F4Zero_10B670(pl) == 0) {
                    goto block_745;
                }
                if (!(irand() & 1)) {
                    goto block_745;
                }
            }
            if (func_00270D00(self) != 0) {
                self->mode = 0;
                self->phase = 0x4B;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
block_745:
            if (irand() & 1) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x15;
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (!(self->playerDist > 9.0f)) {
            break;
        }
        if (!(self->playerDist < 16.0f)) {
            break;
        }
        if (irand() & 3) {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
        self->mode = 0;
        self->phase = 0x16;
        self->step = 0;
        self->stepArg = 0;
        goto ret1;
        self->mode = 0;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        goto ret1;
    case 0x26A:
        if ((self->sub0 != NULL) && (Obj2810_GetField1560_Bit0(self->sub0) != 0)) {
            break;
        }
        if ((self->playerDist > 36.0f) && ((irand() % 3U) == 0) && (self->sub0 != NULL)) {
            Obj2810_ClearState_5((char *)self->sub0);
            goto ret0;
        }
        if ((self->idleTimer <= 0.0f) && !(getItemNumInRoom() >= 5U)) {
            count = func_002919C0(&D_005864F0, 0x220, 0x220) + func_002919C0(&D_005864F0, 0x220, 0x221);
            if (!((count + func_002919C0(&D_005864F0, 0x220, 0x222)) >= 2)) {
                self->phase = 0xAC;
                {
                    s32 one = 1;
                    self->idleTimer = 5400.0f;
                    self->mode = 0;
                    self->step = 0;
                    self->stepArg = 0;
                    return one;
                }
            }
        }
        anchorDist = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &D_005850B0.x);
        if (!(self->unk16E0 > 0)) {
            if (!(anchorDist > 64.0f)) {
                goto block_776;
            }
            if (self->playerDist > 100.0f && (irand() & 1)) {
                self->mode = 0;
                self->phase = 0xA2;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            self->unk16E0 = 0x258;
            self->phase = 0xA9;
            self->step = 0;
            self->stepArg = 0;
            self->mode = 0;
            return 1;
        }
block_776:
        if (self->playerDist < 36.0f) {
            if (!(irand() & 7) && (self->sub0 != NULL)) {
                Obj2810_ClearState_5((char *)self->sub0);
                return 0;
            }
            switch (irand() % 5U) { /* jump table D_00444BB0 */
            case 0:
            default:
                self->mode = 0;
                self->phase = 0xA3;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            case 1:
                self->mode = 0;
                self->phase = 0xA3;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            case 2:
                self->mode = 0;
                self->phase = 0xA4;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            case 3:
            case 4:
                self->mode = 0;
                self->phase = 0xAA;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            }
        }
        if (self->playerDist > 100.0f) {
            if (!((self->hpMax / 2) < self->hp)) {
                pick = irand() % 3U;
            } else {
                pick = irand() & 1;
            }
            switch (pick) {
            case 1:
                self->mode = 0;
                self->phase = 0xAB;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            case 2:
                self->mode = 0;
                self->phase = 0xA8;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            case 0:
            default:
                self->mode = 0;
                self->phase = 0xA6;
                self->step = 0;
                self->stepArg = 0;
                goto ret1;
            }
            self->mode = 0;
            self->phase = 0xA6;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
    }
    if (self->unk16E0 != 0) {
        goto ret0;
    }
    switch (self->emNo) { /* jump table D_00444BD0 */
    case 0x214:
    case 0x215:
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 16.0f)) {
            goto ret0;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            goto ret0;
        }
        if (!((irand() ^ 1) & 1)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->unk16E0 = 0x12C;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        self->mode = 0;
        return 1;
    case 0x228:
        if (!(self->playerDist > 12.25f)) {
            return 0;
        }
        if (self->emFlags2 & 8) {
            self->mode = 0;
            self->phase = 0x10;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->mode = 0;
            self->phase = 0xF;
            self->step = 0;
            self->stepArg = 0;
        }
        self->unk16E0 = 0x12C;
        return 1;
    case 0x250:
    case 0x251:
        level4 = cCoreSave_getGameLevel(&D_00569B70);
        if (level4 == 1) {
            goto block_827;
        }
        if (level4 <= 0) {
            goto block_827;
        }
        if (level4 >= 6) {
            goto block_827;
        }
        if (!(self->playerDist > 12.25f)) {
            goto block_827;
        }
        if (!(self->playerDist < 225.0f)) {
            goto block_827;
        }
        if (((irand() % 3U) == 0) || (self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x12C;
            self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
            if ((self->playerDist > 12.25f) && (self->playerDist < 20.25f) && ((irand() % 3U) == 0)) {
                self->mode = 0;
                self->phase = 0x1E;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            if (self->playerDist > 49.0f || (irand() & 1)) {
                if (self->emNo == 0x251 && (irand() & 3)) {
                    self->stepArg = 1;
                    self->step = 0;
                    self->phase = 0x23;
                    self->mode = 0;
                } else {
                    self->mode = 0;
                    self->phase = 0x23;
                    self->step = 0;
                    self->stepArg = 0;
                }
            } else {
                self->mode = 0;
                self->phase = 0x20;
                self->step = 0;
                self->stepArg = 0;
            }
            goto ret1;
        }
        self->unk16E0 = 0x1E;
    case 0x20A:
    case 0x247:
block_827:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        level5 = cCoreSave_getGameLevel(&D_00569B70);
        if (!(level5 <= 0)) {
            if (!(level5 < 5)) {
                if (level5 == 5) {
                    goto block_844;
                }
                ;
            }
        }
        if (irand() & 3) {
            self->mode = 0;
            self->phase = 0x1A;
            self->step = 0;
            self->stepArg = 0;
            goto block_852;
        }
        if ((u32) (self->emNo - 0x250) < 2U && (irand() & 1)) {
            if (self->emNo == 0x251 && (irand() & 3)) {
                self->mode = 0;
                self->phase = 0x23;
                self->step = 0;
                self->stepArg = 1;
            } else {
                self->mode = 0;
                self->phase = 0x23;
                self->step = 0;
                self->stepArg = 0;
            }
        } else {
            self->mode = 0;
            self->phase = 0x19;
            self->step = 0;
            self->stepArg = 0;
        }
        goto block_852;
block_844:
        if ((u32) (self->emNo - 0x250) < 2U && (irand() & 1)) {
            if (self->emNo == 0x251 && (irand() & 3)) {
                self->mode = 0;
                self->phase = 0x23;
                self->step = 0;
                self->stepArg = 1;
            } else {
                self->mode = 0;
                self->phase = 0x23;
                self->step = 0;
                self->stepArg = 0;
            }
        } else {
            self->mode = 0;
            self->phase = 0x19;
            self->step = 0;
            self->stepArg = 0;
        }
block_852:
        self->unk16E0 = 0x12C;
        return 1;
    case 0x245:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 100.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        {
            s32 one = 1;
            self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
            self->mode = 0;
            self->phase = 0x1C;
            self->step = 0;
            self->stepArg = 0;
            self->unk16E0 = 0x12C;
            return one;
        }
    case 0x260:
        if (!(self->playerDist > 12.25f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->unk16E0 = 0x12C;
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if ((self->playerDist < 25.0f) && (irand() & 1)) {
            self->mode = 0;
            self->phase = 0x16;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x23;
            self->step = 0;
            self->stepArg = 0;
            goto ret1;
        }
        self->mode = 0;
        self->phase = 0x1A;
        self->step = 0;
        self->stepArg = 0;
ret1:
        return 1;
    case 0x264:
        if (self->idleTimer > 0.0f) {
            goto ret0;
        }
        if (!(self->playerDist > 49.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (self->subA == NULL) {
            goto ret0;
        }
        if (Obj0000_Get_Field_1560_Bit0_27DD00(self->subA) != 0) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x45;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        self->unk16E0 = 0x12C;
        self->mode = 0;
        self->phase = 0x1A;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x265:
        if (self->idleTimer > 0.0f) {
            goto ret0;
        }
        if (self->emFlags2 & 0x20000000) {
            if (!(self->playerDist > 16.0f)) {
                goto ret0;
            }
            if (!(self->playerDist < 144.0f)) {
                goto ret0;
            }
            switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444DC0 */
            case 1:
            default:
                step4 = 4;
                break;
            case 2:
                step4 = 8;
                break;
            case 3:
            case 4:
                step4 = 0xC;
                break;
            case 5:
                step4 = 0x10;
            }
            if ((u32) (irand() & 0x1F) >= step4) {
                self->unk16E0 = 0x1E;
                goto ret0;
            }
            if (irand() & 1) {
                self->mode = 0;
                self->phase = 0x17;
                self->step = 0;
                self->stepArg = 0;
            } else {
                self->mode = 0;
                self->phase = 0x31;
                self->step = 0;
                self->stepArg = 0;
            }
            self->unk16E0 = 0x384;
            return 1;
        }
        if (!(self->playerDist > 25.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 49.0f)) {
            goto ret0;
        }
        if ((irand() % 5U) != 3) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x30;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->mode = 0;
            self->phase = 0x17;
            self->step = 0;
            self->stepArg = 0;
        }
        self->unk16E0 = 0x12C;
        return 1;
    case 0x278:
        if (D_00747A50 != 0x303) {
            goto ret0;
        }
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (self->hp >= (self->hpMax / 2)) {
            goto ret0;
        }
        if (!(self->unk1728 <= 0.0f)) {
            goto ret0;
        }
        self->mode = 0;
        self->phase = 0x8C;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x20C:
    case 0x24F:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        {
            s32 one = 1;
            self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
            self->mode = 0;
            self->phase = 0x19;
            self->step = 0;
            self->stepArg = 0;
            self->unk16E0 = 0x12C;
            return one;
        }
    case 0x20D:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        {
            s32 one = 1;
            self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
            self->mode = 0;
            self->phase = 0x25;
            self->step = 0;
            self->stepArg = 0;
            self->unk16E0 = 0x12C;
            return one;
        }
    case 0x20E:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (func_00294A78(&D_005864F0) != 0) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            goto block_1089;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        D_005864F0.unk541 = -0x6A;
        {
            s32 one = 1;
            self->phase = 0x27;
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->unk16E0 = 0x12C;
            return one;
        }
    case 0x213:
    case 0x217:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (func_00294A78(&D_005864F0) != 0) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            goto block_1089;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        D_005864F0.unk541 = -0x6A;
        {
            s32 one = 1;
            self->phase = 0x49;
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->unk16E0 = 0x12C;
            return one;
        }
    case 0x20B:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x1F;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->mode = 0;
            self->phase = 0x1B;
            self->step = 0;
            self->stepArg = 0;
        }
        self->unk16E0 = 0x12C;
        return 1;
    case 0x20F:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->unk1714 <= 0.0f)) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 36.0f)) {
            goto ret0;
        }
        if (self->hp < (self->hpMax / 2)) {
            self->mode = 0;
            self->phase = 0x36;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if ((irand() & 1) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            return 1;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if ((irand() & 1) || self->playerDist > 64.0f) {
            self->mode = 0;
            self->phase = 0x34;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->mode = 0;
            self->phase = 0x63;
            self->step = 0;
            self->stepArg = 0;
        }
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x210:
    case 0x226:
        if (!(plTurn < 0.5235988f)) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 64.0f)) {
            goto ret0;
        }
        if (((irand() % 3U) != 0) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            return 1;
        }
        self->mode = 0;
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        self->phase = 0x32;
        self->step = 0;
        self->stepArg = 0;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            goto ret0;
        }
        if (!(self->idleTimer <= 0.0f)) {
            goto ret0;
        }
        if (!(irand() & 3) || (self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->idleTimer = 300.0f;
            {
                s32 one = 1;
                self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
                self->phase = 0x38;
                self->step = 0;
                self->stepArg = 0;
                self->mode = 0;
                return one;
            }
        }
        self->idleTimer = 30.0f;
        goto ret0;
    case 0x205:
    case 0x207:
    case 0x224:
        if (!(self->playerDist > 6.25f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if ((irand() & 1) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if ((irand() & 3) && (self->playerDist > 16.0f) && (func_00294A78(&D_005864F0) == 0) && (plTurn < 0.5235988f)) {
            switch (irand() & 1) {
            default:
            case 0:
                self->mode = 0;
                self->phase = 0xC;
                self->step = 0;
                self->stepArg = 0;
                break;
            case 1:
                self->mode = 0;
                self->phase = 0x11;
                self->step = 0;
                self->stepArg = 0;
                break;
            }
            func_0026EE40(self, 0x64, 0x1E);
            return 1;
        }
        if (pl->unk690 != self) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (!(self->playerDist < 36.0f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x29;
            self->step = 0;
        } else {
            self->mode = 0;
            self->phase = 0xD;
            self->step = 0;
        }
        self->stepArg = 0;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x241:
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 16.0f)) {
            goto ret0;
        }
        if (!(irand() & 1)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->unk16E0 = 0x12C;
        self->phase = 0x17;
        self->step = 0;
        self->stepArg = 0;
        self->mode = 0;
        return 1;
    case 0x206:
        if (pl->unk690 != self) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 36.0f)) {
            goto ret0;
        }
        if ((irand() & 1) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if (irand() & 1) {
            self->mode = 0;
            self->phase = 0x29;
            self->step = 0;
            self->stepArg = 0;
        } else {
            self->mode = 0;
            self->phase = 0xD;
            self->step = 0;
            self->stepArg = 0;
        }
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x208:
        if (!(self->playerDist > 6.25f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if ((irand() & 1) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if (!(irand() & 3)) {
            goto block_1022;
        }
        if (!(self->playerDist > 16.0f)) {
            goto block_1023;
        }
        if (!(plTurn < 0.5235988f)) {
            goto block_1022;
        }
        if (self->fx4 == NULL) {
            goto block_1022;
        }
        if (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(self->fx4) != 0) {
            goto block_1022;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0xE;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
T2A:
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x2A;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
block_1022:
block_1023:
        if (self->playerDist < 16.0f) goto T2A;
        self->unk16E0 = 0x1E;
        goto ret0;
    case 0x220:
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if ((irand() & 3) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        level6 = cCoreSave_getGameLevel(&D_00569B70);
        if (level6 == 1) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (level6 <= 0) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (level6 >= 6) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->mode = 0;
        self->step = 0;
        self->phase = 0x23;
        self->stepArg = 2;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x221:
    case 0x222:
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if ((irand() & 3) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        level7 = cCoreSave_getGameLevel(&D_00569B70);
        if (level7 == 1) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (level7 <= 0) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (level7 >= 6) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x2E;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
    case 0x223:
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 36.0f)) {
            goto ret0;
        }
        self->unk16E0 = 0x1E;
        if ((irand() % 5U) != 3) {
            goto ret0;
        }
        self->unk16E0 = 0x12C;
        self->phase = 0x24;
        self->step = 0;
        self->stepArg = 0;
        self->mode = 0;
        return 1;
    case 0x21A:
    case 0x21B:
    case 0x21D:
    case 0x21E:
    case 0x225:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x248:
    case 0x24C:
    case 0x24D:
    case 0x25A:
        if ((self->emNo == 0x22C) || (self->emNo == 0x25A)) {
            if ((self->playerDist > 6.25f) && (self->playerDist < 12.25f) && !(cCoreSave_getGameLevel(&D_00569B70) < 2)) {
                self->mode = 0;
                self->phase = 0x17;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
        }
        if (self->weapon366 == 0) {
            goto block_1056;
        }
block_1054:
        if (!(self->playerDist < 25.0f)) {
            goto ret0;
        }
        goto block_1099;
block_1056:
        if ((u8) self->unk186B < 4U) {
            goto ret0;
        }
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 25.0f)) {
            goto ret0;
        }
        if (self->emNo == 0x21B) {
            goto ret0;
        }
        if (self->emNo == 0x22D) {
            goto ret0;
        }
        if (irand() & 3) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (func_00270D00(self) == 0) {
            goto ret0;
        }
        self->unk16E0 = 0x12C;
        self->phase = 0x4B;
        self->step = 0;
        self->stepArg = 0;
        self->mode = 0;
        return 1;
    case 0x249:
    case 0x24E:
        if (self->weapon366 != 0) {
            goto block_1054;
        }
        if (self->emFlags & 0x200) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 36.0f)) {
            goto ret0;
        }
        if (self->hp >= ((s16) self->hpMax / 3)) {
            goto ret0;
        }
        if (!(irand() & 1)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        cEffectParam_init(&param);
        param.unk70 = 0;
        param.size = self->scale.y;
        param.unk72 = 0;
        param.unk74 = 0;
        param.unk78 = 0;
        SetEffect(0x58, 0xB1, (cObj *)self, &param, 0xB, EFFECT_FOLLOW_OWNER);
        self->unk16EC = 0x3E7;
        self->unk770 = 90.0f;
        self->phase = 0x36;
        self->unk1718 = 0;
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x22F:
        angLimit = 25.0f;
        if (self->playerDist < angLimit && self->weapon366 != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x48;
            func_0026EE40(self, 0x64, 0x1E);
            self->unk16E0 = 0x1E;
            return 1;
        }
        if (!(self->playerDist > 6.25f)) {
            goto ret0;
        }
        if (!(self->playerDist < 225.0f)) {
            goto ret0;
        }
        if ((irand() & 1) && !(self->emFlags2 & CEM00_FLAG2_RAY_GOTO)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_RAY_GOTO;
        if (!(irand() & 3)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (!(plTurn < 0.5235988f)) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (self->fx4 == NULL) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        if (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(self->fx4) != 0) {
            self->unk16E0 = 0x1E;
            goto ret0;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0xE;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
block_1089:
        self->unk16E0 = 0x1E;
        goto ret0;
    case 0x21C:
        if (!(self->playerDist < 20.25f)) {
            goto ret0;
        }
        if (self->weapon366 == 0) {
            goto ret0;
        }
        if ((irand() % 3U) == 0) {
            if (self->hp < (self->hpMax / 2)) {
                self->mode = 0;
                self->step = 0;
                self->stepArg = 0;
                self->phase = 0x16;
                func_0026EE40(self, 0x64, 0x1E);
                return 1;
            }
        }
        if ((irand() % 3U) != 0) {
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            self->phase = 0x48;
            func_0026EE40(self, 0x64, 0x1E);
            self->unk16E0 = 0x1E;
            return 1;
        }
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x4B;
        func_0026EE40(self, 0x64, 0x1E);
        return 1;
block_1099:
        self->mode = 0;
        self->step = 0;
        self->stepArg = 0;
        self->phase = 0x48;
        func_0026EE40(self, 0x64, 0x1E);
        self->unk16E0 = 0x1E;
        return 1;
    case 0x252:
        if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(pl) != 0) {
            goto ret0;
        }
        if ((self->playerDist > 9.0f) && (self->playerDist < 25.0f)) {
            if (!(irand() & 3) && (func_00270D00(self) != 0)) {
                self->stepArg = 0;
                self->mode = 0;
                self->step = 0;
                self->phase = 0x4B;
                return 1;
            }
            ;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        self->mode = 0;
        self->phase = 0x23;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x275:
    case 0x276:
        if ((self->emFlags2 & 0x100) && !(self->unk1869 <= 0) && (self->playerDist > 9.0f)) {
            self->mode = 0;
            self->phase = 0x39;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        }
        if ((self->emFlags2 & 0x380) != 0) {
            goto ret0;
        }
        if (!(self->playerDist > 9.0f)) {
            goto ret0;
        }
        if (self->unk17A8 < 0x1F) {
            goto ret0;
        }
        self->mode = 0;
        self->phase = 0x3A;
        self->step = 0;
        self->stepArg = 0;
        return 1;
    case 0x256:
    case 0x27E:
        if (self->emFlags2 & 0x04000000) {
            goto ret0;
        }
        if (!(self->playerDist > 16.0f)) {
            goto ret0;
        }
        self->unk16E0 = 0x1C2;
        self->phase = 0x23;
        self->step = 0;
        self->stepArg = 0;
        self->mode = 0;
        return 1;
    case 0x209:
        if (!(self->playerDist > 36.0f)) {
            goto ret0;
        }
        if (!(self->playerDist < 64.0f)) {
            goto ret0;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444DE0 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            goto ret0;
        }
        self->step = 0;
        self->stepArg = 0;
        self->unk16E0 = 0x96;
        self->phase = 0x17;
        self->mode = 0;
        return 1;
    case 0x21F:
        if (self->emFlags2 & 0x100000) {
            goto ret0;
        }
        if ((self->playerDist > 9.0f) && (self->idleTimer <= 0.0f)) {
            if (!(func_002919C0(&D_005864F0, (s32) self->actorId, self->emNo) >= 2U)) {
                self->mode = 0;
                self->phase = 0x8B;
                self->step = 0;
                self->stepArg = 0;
                return 1;
            }
            ;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) { /* jump table D_00444E00 */
        case 1:
        default:
            angLimit = 0.5235988f;
            break;
        case 2:
            angLimit = 0.7853982f;
            break;
        case 3:
        case 4:
            angLimit = 1.0471976f;
            break;
        case 5:
            angLimit = 1.5707964f;
        }
        if (!(self->unk768 < angLimit)) {
            goto ret0;
        }
        if (!(self->playerDist > 12.25f)) {
            goto ret0;
        }
        if (!(self->playerDist < 16.0f)) {
            goto ret0;
        }
        self->step = 0;
        self->stepArg = 0;
        self->unk16E0 = 0x96;
        self->phase = 0x17;
        self->mode = 0;
        return 1;
    case 0x211:
    case 0x212:
    case 0x216:
    case 0x218:
    case 0x219:
    case 0x227:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x230:
    case 0x231:
    case 0x232:
    case 0x233:
    case 0x234:
    case 0x235:
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23A:
    case 0x23B:
    case 0x23C:
    case 0x23D:
    case 0x23E:
    case 0x23F:
    case 0x240:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x246:
    case 0x24A:
    case 0x24B:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x257:
    case 0x258:
    case 0x259:
    case 0x25B:
    case 0x25C:
    case 0x25D:
    case 0x25E:
    case 0x25F:
    case 0x261:
    case 0x262:
    case 0x263:
    case 0x266:
    case 0x267:
    case 0x268:
    case 0x269:
    case 0x26A:
    case 0x26B:
    case 0x26C:
    case 0x26D:
    case 0x26E:
    case 0x26F:
    case 0x277:
    case 0x279:
    case 0x27A:
    case 0x27B:
    case 0x27C:
    case 0x27D:
    default:
ret0:
        return 0;
    }
}
