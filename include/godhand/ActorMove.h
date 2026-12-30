/* include/godhand/ActorMove.h - the script steps of a message window (cMessageWin, cMessage.h).
 *
 * A window runs a script of 16-bit commands (0x8C). Four phase bytes at
 * 0xC to 0xF carry where the step stands; the flags word at 0x14 marks a step
 * in progress (bit 3), an ending motion (bit 6) and a reset (bit 12).
 *
 * The names are ours. */
#ifndef GODHAND_ACTORMOVE_H
#define GODHAND_ACTORMOVE_H

#include "godhand/cMessage.h"

#define ACTORMOVE_FLAG_STEP     0x8         /* flags: a step is running */
#define ACTORMOVE_BIT_ENDING    6           /* flags bit: the motion is ending */
#define ACTORMOVE_FLAG_RESET    0x1000      /* flags: the motion was reset */

/* Script commands: the type is the high byte, the argument the next halfword. */
#define ACTORMOVE_CMD_TYPE      0xFF00
#define ACTORMOVE_CMD_END       0x8000      /* go to the end phase */
#define ACTORMOVE_CMD_RESTART   0x9000      /* restart with the move in the argument */

#define ACTORMOVE_PHASE_END     7

/* Set the four phase bytes. Retail emits the 0x0F store first. */
static __inline__ void ActorMove_setPhase(cMessageWin *self, int p0, int p1, int p2, int p3)
{
    self->mode = p0;
    self->state = p1;
    self->sub = p2;
    self->unk0F = p3;
}

extern void func_002B21F0(cMessageWin *self, unsigned short id);

#endif
