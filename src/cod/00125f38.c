/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cEm00.h"
#include "godhand/cActionButton.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/newlibStdlib.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/globals.h"
#include "godhand/cVec.h"

/* Stops the catch sound and clears its handle and the music duck bit. The helper is our guess. */
static __inline__ void stopCatchSe(pl00 *self)
{
    cSnd *snd = sndSys();

    cSnd_SeStop(snd, self->unk161C);
    self->unk161C = 0;
    snd->flagsB0 &= ~CSND_F_BGM_DUCK;
    snd->flagsAC &= ~CSND_F_BGM_DUCK;
}

/* How far (squared, XZ) the held enemy may be for the throw, by its number. Retail tests 0x260,
 * 0x264 and 0x265 one by one (0x125FF0 to 0x126028) and loads 49.0f again in the default arm
 * (0x12602C). With the three cases joined, or without the default arm: 524 for 526 instructions.
 * The helper is our guess. */
static __inline__ float catchRangeSq(cGameObj *held)
{
    float range = 49.0f;

    if (held != 0) {
        switch (held->emNo) {
        default:
            range = 49.0f;
            break;
        case 0x260:
            range = 81.0f;
            break;
        case 0x264:
            range = 81.0f;
            break;
        case 0x265:
            range = 81.0f;
            break;
        case EM_NO_SCREEN_GHOST:
            range = 144.0f;
            break;
        }
    }
    return range;
}

/* The catch prompt was answered with command prompt->index. Nothing happens without a prompt or
 * for a command outside 0 to 30. Commands 1 to 5, 7, 10, 12 and 15 to 22 need a held object
 * within catchRangeSq, command 25 one of kind "cEm00". Otherwise the command picks the throw
 * (base.phase and stepArg), some commands also letting the object go (0, 8, 9, 30) or stopping
 * the catch sound; the prompt is dropped, hitFlash is set to 30 and the objects at 0x698 and
 * 0x6A0 are made to fall. With an object still held, unk648 is set to 90, and for the commands
 * that turn, the player faces the object (an object with id 0x200 to 0x2FF and a number other
 * than 0x264, 0x265 and 0x26A faces the player too) and is placed at the command's offset from
 * it in XZ. */
__attribute__((section(".text.pl00_runPromptCommand")))
void pl00_runPromptCommand(pl00 *self)
{
    cVec off;
    cActionButtonEnt *prompt;
    int turn;

    CVEC_ZERO(off);
    turn = 0;
    prompt = self->prompt;
    if (prompt != 0) {
        int cmd;

        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 2.5f;
        cmd = prompt->index;
        switch (cmd) {
        case 1: case 2: case 3: case 4: case 5: case 7: case 10: case 12:
        case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
            if (self->held == 0) {
                return;
            }
            {
                /* Read before the call (0x125FBC); our guess at a local. With
                 * self->base.pos in the call: 524 for 526 instructions. */
                cVec *from = self->base.pos;
                float dist = distSqXZ(from, cGameObj_vGetPos(self->held));

                if (catchRangeSq(self->held) < dist) {
                    return;
                }
            }
            break;
        case 0: case 6: case 8: case 9: case 11: case 13: case 14: case 23:
        case 24: case 25: case 26: case 27: case 28: case 29: case 30:
            break;
        case 31: /* for the range of 32 at 0x125F84; else 1 word differs (of 526) */
        default:
            return;
        }
        /* A second switch on cmd, with its own range check and table (0x126068). */
        switch (cmd) {
        case 0:
            self->held = 0;
            cGameObj_setPhase(&self->base, 0, 0x27, 0);
            stopCatchSe(self);
            break;
        case 30:
            self->held = 0;
            cGameObj_setPhase(&self->base, 0, 0x27, 1);
            stopCatchSe(self);
            break;
        case 1:
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x18, 0);
            break;
        case 26:
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x18, 1);
            break;
        case 2:
            off.z = 3.3f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x1D, 0);
            break;
        case 27:
            off.z = 3.3f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x1D, 1);
            break;
        case 3:
            cGameObj_setPhase(&self->base, 0, 0x19, 0);
            break;
        case 28:
            cGameObj_setPhase(&self->base, 0, 0x19, 1);
            break;
        case 4:
            off.z = 4.5f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x1C, 0);
            break;
        case 5:
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x1A, 0);
            break;
        case 6:
        case 24:
            cGameObj_setPhase(&self->base, 0, 0x1E, 0);
            break;
        case 7:
            off.x = -0.14f;
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x20, 0);
            break;
        case 8:
            self->held = 0;
            cGameObj_setPhase(&self->base, 0, 0x28, 0);
            stopCatchSe(self);
            break;
        case 9:
            self->held = 0;
            cGameObj_setPhase(&self->base, 0, 0x28, 1);
            stopCatchSe(self);
            break;
        case 10:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x21, 0);
            stopCatchSe(self);
            break;
        case 11:
            off.z = 1.34f;
            cGameObj_setPhase(&self->base, 0, 0x29, 0);
            stopCatchSe(self);
            break;
        case 12:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 0);
            stopCatchSe(self);
            break;
        case 13:
            cGameObj_setPhase(&self->base, 0, 0x22, 0);
            stopCatchSe(self);
            break;
        case 14:
            cGameObj_setPhase(&self->base, 0, 0x23, 0);
            stopCatchSe(self);
            break;
        case 29:
            cGameObj_setPhase(&self->base, 0, 0x23, 1);
            stopCatchSe(self);
            break;
        case 15:
            off.z = 2.0f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x2A, 0);
            stopCatchSe(self);
            break;
        case 16:
            off.z = 2.0f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x25, 0);
            stopCatchSe(self);
            break;
        case 17:
            off.z = 1.5f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x1B, 0);
            break;
        case 18:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 1);
            stopCatchSe(self);
            break;
        case 19:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 2);
            stopCatchSe(self);
            break;
        case 20:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 3);
            stopCatchSe(self);
            break;
        case 21:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 4);
            stopCatchSe(self);
            break;
        case 22:
            off.z = 1.34f;
            turn = 1;
            cGameObj_setPhase(&self->base, 0, 0x24, 5);
            stopCatchSe(self);
            break;
        case 23:
            cGameObj_setPhase(&self->base, 0, 0x1F, 0);
            stopCatchSe(self);
            break;
        case 25:
            if (self->held == 0) {
                return;
            }
            if (func_003A5678(D_0041B940, self->held->kindName) != 0) {
                return;
            }
            cGameObj_setPhase(&self->base, 0, 0x26, 0);
            stopCatchSe(self);
            break;
        /* for the range of 32 at 0x126068; else 1 word differs (of 526) */
        case 31:
        default:
            return;
        }
        self->prompt = 0;
        self->base.hitFlash = 30.0f;
        CallWithAndClearField698_12AC28(self);
        func_0012B928(self);
        if (self->held != 0) {
            self->unk648 = 0x5A;
            if (turn) {
                /* Read before the call (0x126580); our guess at a local. With self->base.pos in the
                 * call: 133 words differ (of 526). */
                cVec *from = self->base.pos;

                self->base.rot.y += Turn_dest(&from->x, self->base.rot.y,
                                              &cGameObj_vGetPos(self->held)->x, 3.14159265f);
                self->base.rot.y = Adjust_theta(self->base.rot.y);
                if (cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF) {
                    switch (self->held->emNo) {
                    case 0x264:
                    case 0x265:
                    case EM_NO_SCREEN_GHOST:
                        break;
                    default:
                        self->held->rot.y += Turn_dest(&cGameObj_vGetPos(self->held)->x,
                                                       self->held->rot.y,
                                                       &self->base.pos->x, 3.14159265f);
                        self->held->rot.y = Adjust_theta(self->held->rot.y);
                        break;
                    }
                }
                {
                    float mtx[16];
                    cVec rot;
                    cVec d;
                    CVEC_TEMPS;

                    CVEC_ZERO(rot);
                    CVEC_ZERO(d);
                    {
                        /* Read before the call (0x126674), as above; our guess at a local. With
                         * self->base.pos in the macro: 8 words differ (of 526). */
                        cVec *from = self->base.pos;

                        CVEC_SET_SUB_BOUND(d, from, cGameObj_vGetPos(self->held));
                    }
                    rot.x = 0.0f;
                    rot.y = capVu0Atan2(d.x, d.z);
                    rot.z = 0.0f;
                    MtxInitRotVec(mtx, &rot, 0);
                    sceVu0ApplyMatrix(&off, mtx, &off);
                    CVEC_COPY(ret_, cGameObj_vGetPos(self->held));
                    CVEC_ADD_TO(off, &ret_);
                    self->base.pos->x = off.x;
                    self->base.pos->z = off.z;
                }
            }
        }
    }
}
