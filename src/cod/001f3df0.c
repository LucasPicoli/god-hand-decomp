/* sn-2.95.3-136 matched TU. */

#include "godhand/cScenario.h"
#include "godhand/cVecType.h"
#include "godhand/ColiseumEmSelect.h"

extern unsigned char D_0074748C;        /* pause state, bit 2 = menu open */
extern void ColiseumEmSelect_close(ColiseumEmSelect *self);
extern void cScenario_beginRoomJump_2C4548(cScenario *self, int room, float angle, cVec *pos,
                                           int a3, unsigned int t0, int t1);

#define PAUSE_MENU_OPEN    2            /* bit of D_0074748C */
#define JUMP_FADE          0x80000000

/* The arena pick copied out to the scenario's result block. */
typedef struct ArenaPick {
    short stage;                        /* +0x00 */
    unsigned short room;                /* +0x02 the room the arena is in */
    char unk04[0x28 - 0x4];
} ArenaPick;

typedef struct ArenaResult {
    char unk00[0x10];
    short rankA;                        /* 0x10 */
    short rankB;                        /* 0x12 */
    char unk14[4];
    ArenaPick pick;                     /* 0x18 */
} ArenaResult;

extern ArenaResult D_00568240;

/* Fields ColiseumEmSelect.h does not carry yet (R1_residue/ColiseumEmSelect_fields.h). */
#define EMSEL_STEP(s)   (*(int *)((char *)(s) + 0x08))            /* 0 until the jump is started */
#define EMSEL_PICK(s)   (*(ArenaPick *)((char *)(s) + 0x37A8))    /* the arena picked */
#define EMSEL_RANKA(s)  (*(short *)((char *)(s) + 0x37D0))
#define EMSEL_RANKB(s)  (*(short *)((char *)(s) + 0x37D4))

/* Once the menu is open: hand the pick to the scenario, close the arena select and
 * jump to the picked room at its own arrival point. */
__attribute__((section(".text.ColiseumEmSelect_startRoomJump")))
void ColiseumEmSelect_startRoomJump(ColiseumEmSelect *self)
{
    cVec pos;
    int rank;

    if (EMSEL_STEP(self) != 0)
        return;
    if (!((D_0074748C >> PAUSE_MENU_OPEN) & 1))
        return;
    rank = EMSEL_RANKA(self);
    D_00568240.rankA = rank;
    rank = EMSEL_RANKB(self);
    D_00568240.rankB = rank;
    ColiseumEmSelect_close(self);
    cScenario__endSoftEvent(D_003C2F84);
    D_00568240.pick = EMSEL_PICK(self);
    switch (EMSEL_PICK(self).room) {
    case 0x4F:  /* a table entry of its own in retail, the same arm as any other room */
    default:
        pos.x = 3.6f;
        pos.y = 0.0f;
        pos.z = 0.6f;
        pos.w = 1.0f;
        cScenario_beginRoomJump_2C4548(D_003C2F84, 0x4F, -1.5882496f, &pos, 0, JUMP_FADE, 1);
        break;
    case 0x40:
        pos.x = 0.3f;
        pos.y = 1.0f;
        pos.z = 3.8f;
        pos.w = 1.0f;
        cScenario_beginRoomJump_2C4548(D_003C2F84, 0x40, -3.1415927f, &pos, 0, JUMP_FADE, 1);
        break;
    case 0x41:
        pos.x = 0.0f;
        pos.y = 1.0f;
        pos.z = 3.5f;
        pos.w = 1.0f;
        cScenario_beginRoomJump_2C4548(D_003C2F84, 0x41, 3.1415927f, &pos, 0, JUMP_FADE, 1);
        break;
    case 0x42:
        pos.x = 0.0f;
        pos.y = 1.0f;
        pos.z = 3.5f;
        pos.w = 1.0f;
        cScenario_beginRoomJump_2C4548(D_003C2F84, 0x42, 3.1415927f, &pos, 0, JUMP_FADE, 1);
        break;
    case 0x4E:
        pos.x = -3.0f;
        pos.y = 0.0f;
        pos.z = 8.4f;
        pos.w = 1.0f;
        cScenario_beginRoomJump_2C4548(D_003C2F84, 0x4E, -3.1415927f, &pos, 0, JUMP_FADE, 1);
        break;
    }
    EMSEL_STEP(self)++;
}
