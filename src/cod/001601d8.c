/* sn-2.95.3-136 matched TU. */
#include "godhand/cSubScr.h"
#include "godhand/cIDObj.h"
#include "godhand/cModel.h"
#include "godhand/classFADE.h"
#include "godhand/gameWork.h"
#include "godhand/cGameObj.h"
#include "godhand/player.h"
#include "godhand/drawPrim.h"
#include "godhand/cScrSpriteDraw.h"

/* Call virtual method n of a menu screen. */
#define SCREEN_VCALL(s, n) CVCALL_FN(s, n, void (*)(void *))(CVCALL_THIS(s, n))

/* Nonzero once the screen fade has run out. */
#define SUBSCR_FADE_DONE() ((D_00747470.state >> FADE_STATE_DONE_BIT) & 1)

/* The sub screen manager's frame. Does nothing while bit 31 of D_00747A2C.unk00 is set or the
 * open screen is busy. Otherwise runs one step of `open` (nothing when it is 0): open, switch or
 * close the menu screens and the save, load and movie calls, with a screen fade between them; then
 * ticks the overlay fade and, while GameWork flags bit 17 is set, draws the grey screen quad. */
__attribute__((section(".text.func_001601D8")))
void func_001601D8(cSubScr *ss)
{
    cIDObj *screen;
    int i;
    int n;
    int one;                    /* the constant 1, kept in a register through step 5 */

    if (D_00747A2C.unk00 & GAMEWORK_58C_BIT31) {
        return;
    }
    screen = Obj0000_Call_func_0015FD18_Field_48_161288(ss);
    if (screen != 0 && screen->busy != 0) {
        return;
    }
    switch (ss->open) {
    case 0:
        break;
    case 1:
        GAMEWORK_AT(flags5D8) |= GAMEFLAG_FREEZE;
        GAMEWORK_AT(flags5D8) |= 0x80000000;
        GAMEWORK_AT(flags5D8) |= 0x20000000;
        GAMEWORK_AT(flags5D8) |= GAMEFLAG_EFFECT_OFF;
        GAMEWORK_AT(flags5D8) |= GAMEFLAG_HOLD;
        GAMEWORK_AT(flags5E4) |= SYSFLAG_SUBSCR_ON;
        GAMEWORK_AT(flags5D8) |= 0x40000;
        for (i = 0; i < SUBSCR_ENTS; i++) {
            cIDObj *s = ss->ents[i].screen;

            if (s != 0) {
                s->state = 0;
                s->step = 0;
                s->unk5C = 0;
                s->unk5D = 0;
            }
        }
        if (ss->unkEDC & 1) {
            ss->fadeState = 0;
            ss->open = 2;
            break;
        }
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 0xA, 0, 0, 0xFF000000, 0xF);
            ss->fadeState++;
        }
        if (SUBSCR_FADE_DONE()) {
            ss->fadeState = 0;
            ss->open = 2;
        }
        break;
    case 2:
        if (screen != 0) {
            if (ss->kind == 1 || ss->kind == 7) {
                /* (pl00 *): the player is always a pl00 (player.h) */
                pl00_SubscreenMode((pl00 *)Getplayer(), 1);
                GAMEWORK_AT(flags5D8) &= 0x7FFFFFFF;
            }
            SCREEN_VCALL(screen, 2);
            SCREEN_VCALL(screen, 4);
        }
        ss->open++;
        break;
    case 3:
        ss->open++;
        break;
    case 4:
        if ((ss->unkEDC & 2) && !(ss->unkEDC & 0x80)) {
            ss->fadeState = 0;
            ss->open = 5;
            break;
        }
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 8, 0, 0xFF000000, 0, 0xF);
            ss->fadeState++;
        }
        if (D_00747470.state == 0) {
            ss->open = 5;
            ss->fadeState = 0;
            ss->unkEDC &= 0x7F;
        }
        break;
    case 5:
        /* Retail loads 1 into $s2 once (0x16045C), before the screen's virtual calls, and uses
         * it after them at 0x1604F0, 0x160560, 0x1605BC and 0x1605CC. With the literal 1:
         * 624 for 622 instructions. */
        one = 1;
        if (D_007474A0.unk5DC & 0x100000) {
            break;
        }
        if (screen == 0) {
            break;
        }
        SCREEN_VCALL(screen, 5);
        SCREEN_VCALL(screen, 4);
        n = screen->result;
        if (n == -1) {
            ss->open = 8;
        } else if (n == 0xE) {
            ss->nextKind = n;
            ss->open = 0x11;
        } else if (n == 0xC) {
            ss->nextKind = n;
            ss->open = 0xA;
        } else if (n == 0xD) {
            ss->open = 0xE;
            ss->nextKind = n;
        } else if (n == 0xA) {
            if (ss->depth == one) {
                ss->open = 8;
                break;
            }
            ss->depth--;
            ss->open = 6;
            ss->nextKind = ss->stack[ss->depth];
            ss->stack[ss->depth] = -1;
            if (ss->depth >= 3) {
                if (ss->stack[ss->depth - 1] == 3) {
                    ss->selC04 = one;
                }
            } else if (ss->nextKind == 3) {
                ss->sel794 = 2;
            }
        } else if (n != ss->kind) {
            ss->open = 6;
            ss->stack[ss->depth] = ss->kind;
            ss->stackSel[ss->depth] = screen->sel;
            ss->depth++;
            ss->nextKind = screen->result;
            /* n keeps the value the switch tested: retail stores it as the selection
             * (sb $a0 at 0x1605E4). With the literal 1: 1 word differs (of 622). */
            n = ss->nextKind;
            switch (n) {
            case 8:
                ss->selC04 = one;
                break;
            case 1:
                if (ss->kind == 7) {
                    ss->sel374 = n;
                }
                break;
            }
        }
        break;
    case 6:
        ss->unkEDC |= 0x80;
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 0xA, 0, 0, 0xFF000000, 0xF);
            ss->fadeState++;
        }
        if (SUBSCR_FADE_DONE()) {
            ss->fadeState = 0;
            ss->open = 7;
        }
        break;
    case 7:
        if (ss->nextKind == 0xB) {
            GAMEWORK_AT(flags) |= 0x8000;
        }
        if (screen != 0) {
            switch (ss->kind) {
            case 1:
            case 7:
                pl00_SubscreenMode((pl00 *)Getplayer(), 0); /* a pl00, as above */
                ss->open = 0x14;
                break;
            case 0xB:
                GAMEWORK_AT(flags) |= 0x8000;
                break;
            default:
                ss->open = 2;
                break;
            }
            SCREEN_VCALL(screen, 3);
        }
        ss->kind = ss->nextKind;
        break;
    case 20:
        if (Getplayer()->step < 2) {
            ss->open = 2;
            GAMEWORK_AT(flags5D8) |= 0x80000000;
        }
        break;
    case 8:
        if (ss->unkEDC & 0x20) {
            ss->fadeState = 0;
            ss->open = 9;
            break;
        }
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 0xA, 0, 0, 0xFF000000, 0xF);
            ss->fadeState++;
        }
        if (SUBSCR_FADE_DONE()) {
            ss->fadeState = 0;
            ss->open = 9;
        }
        break;
    case 9:
        if (screen != 0) {
            if (ss->kind == 1 || ss->kind == 7) {
                pl00_SubscreenMode((pl00 *)Getplayer(), 0); /* a pl00, as above */
            }
            SCREEN_VCALL(screen, 3);
        }
        ss->kind = -1;
        GAMEWORK_AT(flags5E0) = ss->saved5E0;
        ss->open = 0x15;
        break;
    case 21:
        if (!(ss->unkEDC & 0x10)) {
            if (ss->fadeState == 0) {
                classFADE_start(&D_00747470, 0, 8, 0, 0xFF000000, 0, 0xF);
                ss->fadeState++;
            }
            if (D_00747470.state == 0) {
                break;
            }
        }
        ss->open = 0;
        GAMEWORK_AT(flags5E4) &= ~SYSFLAG_SUBSCR_ON;
        GAMEWORK_AT(flags5D8) = ss->saved5D8;
        ss->fadeState = 0;
        break;
    case 10:
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 0xA, 0, 0, 0xFF000000, 0xF);
            ss->fadeState++;
        }
        if (!SUBSCR_FADE_DONE()) {
            break;
        }
        if (screen != 0) {
            SCREEN_VCALL(screen, 3);
        }
        ss->open = 0xC;
        ss->kind = ss->nextKind;
        ss->fadeState = 0;
        break;
    case 12:
        if (func_00160E78(ss) != 0) {
            ss->open = 0xD;
        }
        break;
    case 13:
        ss->kind = 3;
        ss->sel794 = 3;
        ss->open = 2;
        break;
    case 14:
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 0xA, 0, 0, 0xFF000000, 0xF);
            ss->fadeState++;
        }
        if (!SUBSCR_FADE_DONE()) {
            break;
        }
        if (screen != 0) {
            SCREEN_VCALL(screen, 3);
        }
        ss->open = 0xF;
        ss->kind = ss->nextKind;
        ss->fadeState = 0;
        break;
    case 15:
        if (func_00160F38(ss) != 0) {
            ss->open = 0x10;
        }
        break;
    case 16:
        if (GameFlag_test(GAMEWORK_AT(flags), 0x40)) {
            func_0015FF10(ss);
            cSubScr_SubScrOn(ss, 3, 3, 0x11);
        } else {
            ss->kind = 4;
        }
        ss->open = 2;
        break;
    case 17:
        if (ss->fadeState == 0) {
            classFADE_start(&D_00747470, 0, 8, 0, 0, 0xFF000000, 0xF);
            ss->savedBg.color = D_007474A0.bgColor;
            ss->fadeState++;
        }
        GAMEWORK_AT(flags5D8) |= 0x4000;
        Set_bg_mode(1, 0, 0, 0);
        if (D_00747470.state != 0) {
            break;
        }
        if (screen != 0) {
            SCREEN_VCALL(screen, 3);
        }
        ss->open = 0x12;
        ss->kind = ss->nextKind;
        ss->fadeState = 0;
        /* falls through: the movie step starts in the same frame */
    case 18:
        GAMEWORK_AT(flags5D8) |= 0x4000;
        Set_bg_mode(1, 0, 0, 0);
        if (func_00160FF0(ss) != 0) {
            ss->open = 0x13;
        }
        break;
    case 19:
        Set_bg_mode(1, ss->savedBg.rgb[0], ss->savedBg.rgb[1], ss->savedBg.rgb[2]);
        GAMEWORK_AT(flags5D8) &= ~0x4000;
        func_0015FF10(ss);
        cSubScr_SubScrOn(ss, 6, 0, 0);
        ss->open = 2;
        break;
    }
    FadeOverlay_tick(ss);
    if (GAMEWORK_AT(flags) & 0x20000) {
        Gp_drawGreyScreenQuad(D_003C2FB0, 6, 5);
    }
}
