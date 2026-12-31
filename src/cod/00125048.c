/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/cGameObj.h"
#include "godhand/cActionButton.h"
#include "godhand/cCoreSave.h"
#include "godhand/cHeatSys.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/rand.h"
#include "godhand/cVec.h"
#include "godhand/roomStart.h"
#include "godhand/pl00Fn.h"
#include "godhand/bitWord.h"

#define CMDLIST_MAX      32
#define CMDLIST_SHUFFLES 10
#define CMD_NO_REEL      11             /* needs no reel slot; offered only with language 0 */

/* 1 on the hard difficulty (xori 2 at 0x125128). The helper is our guess; with the test written
 * in place 2 words differ (of 955). */
static __inline__ int Game_isHard(void)
{
    return cCoreSave_getGameDifficulty(&D_00569B70) == 2;
}

/* Command CMD_NO_REEL needs no reel slot. The helper is our guess: retail builds the test as a
 * value (xori at 0x1250BC); written in place it is 953 for 955 instructions. */
static __inline__ int Cmd_isFree(int cmd)
{
    return cmd == CMD_NO_REEL;
}

/* The address of the language data's message n. The helper is our guess. */
static __inline__ int Lang_msg(int n)
{
    int *msg = D_007474A0.langData;

    return msg[n] + (int)msg; /* (int): the table holds offsets from its own start */
}

/* Builds the player's random command list and hands it to the action button manager; returns
 * that entry, or 0 when none is free.
 * - Three groups come from the tables D_003BD4A8, D_003BD4F8 and D_003BD518. A command is taken
 *   when it is 11, its reel slot is set, bit 19 of unk58C is set or bit 1 of debugFlags is set.
 *   With a language other than 0, command 11 is left out; the odd costumes leave out command 6
 *   of the third group.
 * - Command 15 joins the first group below the hard difficulty from level 2 on, when the
 *   room's area byte is set, or when the save's flag 0x4000000 and bit 2 of D_00568240 are.
 *   The third group also gets 11 (language 0, level 3 on) and 24 (odd costumes).
 * - Unless bit 19 of unk58C is set, each group is shuffled; the groups are then joined.
 * - Each command gets its message and is greyed out (arg 1) when: the target is missing, out of
 *   the range its enemy number gives or without hp (most commands); it is missing or without hp
 *   (25); there are too few god items; a line to the target is blocked (25); hp or heat is full
 *   (8 and 9, 0 and 30); or the held enemy can't take it (by enemy number and id range).
 * self is const, as C++'s this would be: retail moves its reload from the stack above the
 * store at 0x1259A4 and branches past it at 0x125D38. Without the const 7 words differ (of
 * 955). */
__attribute__((section(".text.func_00125048")))
cActionButtonEnt *func_00125048(pl00 *const self)
{
    COMMAND_LIST list[CMDLIST_MAX];
    COMMAND_LIST grp0[CMDLIST_MAX];
    COMMAND_LIST grp1[CMDLIST_MAX];
    COMMAND_LIST grp2[CMDLIST_MAX];
    cVec from;
    cVec to;
    unsigned int i;
    unsigned int j;
    unsigned int n0;
    unsigned int n1;
    unsigned int n2;
    unsigned int num;
    int cmd;

    n0 = 0;
    for (i = 0; i < 19; i++) {
        /* retail loads the entry into $a1 and copies it to $s1 (0x1250A0, 0x1250B0): the
         * tests use cmd, the list stores id; so in the next two loops. Without the copy it is
         * 954 for 955 instructions. */
        int id;

        cmd = id = D_003BD4A8[i];
        if (GAMEWORK_AT(language) != 0 && cmd == CMD_NO_REEL) {
            continue;
        }
        if (!Cmd_isFree(cmd) && !cCoreSave_ckReelSlot(&D_00569B70, cmd)
            && !(GAMEWORK_AT(unk58C) & 0x80000)
            && !TestBitOf(GAMEWORK_AT(debugFlags), 1)) {
            continue;
        }
        grp0[n0++].id = id;
    }
    if (!Game_isHard() && cCoreSave_getGameLevel(&D_00569B70) >= 2) {
        /* retail forms the block's address to read room (0x125148); with D_007474A0.room
         * 1 word differs (of 955) */
        GameWork *g = &D_007474A0;

        if (ROOM_AREA(g->room) != 0
            || ((D_00569B70.data->flags & 0x4000000)
                /* (const int *): TestBit takes the word's address */
                && TestBit((const int *)&D_00568240.flags, 2))) {
            grp0[n0++].id = 15;
        }
    }

    n1 = 0;
    for (i = 0; i < 8; i++) {
        int id;

        cmd = id = D_003BD4F8[i];
        if (GAMEWORK_AT(language) != 0 && cmd == CMD_NO_REEL) {
            continue;
        }
        if (!Cmd_isFree(cmd) && !cCoreSave_ckReelSlot(&D_00569B70, cmd)
            && !(GAMEWORK_AT(unk58C) & 0x80000)
            && !TestBitOf(GAMEWORK_AT(debugFlags), 1)) {
            continue;
        }
        grp1[n1++].id = id;
    }

    n2 = 0;
    for (i = 0; i < 2; i++) {
        int id;

        cmd = id = D_003BD518[i];
        if (GAMEWORK_AT(language) != 0 && cmd == CMD_NO_REEL) {
            continue;
        }
        switch (cCoreSave_getCostumeNo(&D_00569B70)) {
        case 0:
        case 2:
        case 4:
        case 6:
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            if (cmd == 6) {
                continue;
            }
            break;
        }
        if (!Cmd_isFree(cmd) && !cCoreSave_ckReelSlot(&D_00569B70, cmd)
            && !(GAMEWORK_AT(unk58C) & 0x80000)
            && !TestBitOf(GAMEWORK_AT(debugFlags), 1)) {
            continue;
        }
        grp2[n2++].id = id;
    }
    if (D_007474A0.language == 0 && cCoreSave_getGameLevel(&D_00569B70) >= 3) {
        grp2[n2++].id = CMD_NO_REEL;
    }
    switch (cCoreSave_getCostumeNo(&D_00569B70)) {
    case 0:
    case 2:
    case 4:
    case 6:
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        grp2[n2++].id = 24;
        break;
    }

    if (!(GAMEWORK_AT(unk58C) & 0x80000)) {
        for (i = 0; i < CMDLIST_SHUFFLES; i++) {
            for (j = 0; j < n0; j++) {
                unsigned int k = irand() % n0;
                /* cmd again: retail keeps the swapped id in $a1, where the loops above have the
                 * command (0x1253FC); with a temporary of its own 182 words differ (of 955) */
                cmd = grp0[j].id;

                grp0[j].id = grp0[k].id;
                grp0[k].id = cmd;
            }
        }
        for (i = 0; i < CMDLIST_SHUFFLES; i++) {
            for (j = 0; j < n1; j++) {
                unsigned int k = irand() % n1;
                cmd = grp1[j].id;

                grp1[j].id = grp1[k].id;
                grp1[k].id = cmd;
            }
        }
        for (i = 0; i < CMDLIST_SHUFFLES; i++) {
            for (j = 0; j < n2; j++) {
                unsigned int k = irand() % n2;
                cmd = grp2[j].id;

                grp2[j].id = grp2[k].id;
                grp2[k].id = cmd;
            }
        }
    }

    num = 0;
    for (i = 0; i < n0; i++) {
        list[num++].id = grp0[i].id;
    }
    for (i = 0; i < n1; i++) {
        list[num++].id = grp1[i].id;
    }
    for (i = 0; i < n2; i++) {
        list[num++].id = grp2[i].id;
    }

    for (i = 0; i < num; i++) {
        cGameObj *target;
        float dist;
        float range;

        switch (list[i].id) {
        case 0:
        default:
            list[i].cmd = Lang_msg(1);
            break;
        case 1:
            list[i].cmd = Lang_msg(3);
            break;
        case 2:
            list[i].cmd = Lang_msg(4);
            break;
        case 3:
            list[i].cmd = Lang_msg(5);
            break;
        case 4:
            list[i].cmd = Lang_msg(6);
            break;
        case 5:
            list[i].cmd = Lang_msg(7);
            break;
        case 6:
            list[i].cmd = Lang_msg(8);
            break;
        case 7:
            list[i].cmd = Lang_msg(9);
            break;
        case 8:
            list[i].cmd = Lang_msg(10);
            break;
        case 9:
            list[i].cmd = Lang_msg(11);
            break;
        case 10:
            list[i].cmd = Lang_msg(12);
            break;
        case 11:
            list[i].cmd = Lang_msg(13);
            break;
        case 12:
            list[i].cmd = Lang_msg(14);
            break;
        case 13:
            list[i].cmd = Lang_msg(15);
            break;
        case 14:
            list[i].cmd = Lang_msg(16);
            break;
        case 15:
            list[i].cmd = Lang_msg(18);
            break;
        case 16:
            list[i].cmd = Lang_msg(17);
            break;
        case 17:
            list[i].cmd = Lang_msg(19);
            break;
        case 18:
            list[i].cmd = Lang_msg(21);
            break;
        case 19:
            list[i].cmd = Lang_msg(22);
            break;
        case 20:
            list[i].cmd = Lang_msg(23);
            break;
        case 21:
            list[i].cmd = Lang_msg(24);
            break;
        case 22:
            list[i].cmd = Lang_msg(25);
            break;
        case 23:
            list[i].cmd = Lang_msg(26);
            break;
        case 24:
            list[i].cmd = Lang_msg(27);
            break;
        case 25:
            list[i].cmd = Lang_msg(31);
            break;
        case 26:
            list[i].cmd = Lang_msg(28);
            break;
        case 27:
            list[i].cmd = Lang_msg(20);
            break;
        case 28:
            list[i].cmd = Lang_msg(29);
            break;
        case 29:
            list[i].cmd = Lang_msg(30);
            break;
        case 30:
            list[i].cmd = Lang_msg(2);
            break;
        }
        list[i].arg = 0;

        target = self->held;
        if (target != 0) {
            /* loaded before the getter call (lw $s0 at 0x1259B8); without the local 6 words
             * differ (of 955) */
            cVec *pos = self->base.pos;

            dist = distSqXZ(pos, cGameObj_vGetPos(target));
        } else {
            dist = 999.9f * 999.9f;
        }

        switch (list[i].id) {
        default:
            range = 5.0f * 5.0f;
            if (self->held != 0) {
                switch (self->held->emNo) {
                default:
                    /* set again here: retail reloads 25 (0x125A70); without it, 953 for 955
                     * instructions */
                    range = 5.0f * 5.0f;
                    break;
                case 0x260:
                case 0x264:
                    range = 7.0f * 7.0f;
                    break;
                /* its own arm: retail tests 0x264 and 0x265 one at a time (0x125A38 to
                 * 0x125A60); one label list would test a range, as at 0x125D8C to 0x125D98,
                 * and gives 953 for 955 instructions */
                case 0x265:
                    range = 7.0f * 7.0f;
                    break;
                case 0x26A:
                    range = 10.0f * 10.0f;
                    break;
                }
                if (self->held->hp <= 0) {
                    list[i].arg = 1;
                }
            }
            if (range < dist) {
                list[i].arg = 1;
            }
            break;
        case 0:
        case 6:
        case 8:
        case 9:
        case 11:
        case 13:
        case 14:
        case 23:
        case 24:
        case 29:
        case 30:
            break;
        case 25:
            if (self->held == 0 || self->held->hp <= 0) {
                list[i].arg = 1;
            }
            break;
        }

        switch (list[i].id) {
        case 5:
        case 8:
        case 10:
        case 12:
        case 17:
        case 23:
        case 28:
        case 30:
            if (cCoreSave_getGodItemNum(&D_00569B70) < 2) {
                list[i].arg = 1;
            }
            break;
        case 6:
        case 9:
        case 24:
            if (cCoreSave_getGodItemNum(&D_00569B70) < 3) {
                list[i].arg = 1;
            }
            break;
        /* the jump table (D_0041C990) starts at command 0; without this label it is 956 for
         * 955 instructions */
        case 0:
            break;
        }

        if (self->held != 0 && list[i].id == 25) {
            CVEC_ZERO(from);
            CVEC_ZERO(to);
            CVEC_ASSIGN(from, self->base.pos);
            target = self->held;
            CVEC_ASSIGN(to, cGameObj_vGetPos(target));
            from.y += 1.0f;
            to.y += 1.0f;
            if (ChkLine(&from, &to, 0, 0, 7, 0x24, 0, 0, 0, 0, 0, 0, 1)) {
                list[i].arg = 1;
            }
            if (ChkLine(&to, &from, 0, 0, 7, 0x24, 0, 0, 0, 0, 0, 0, 1)) {
                list[i].arg = 1;
            }
        }

        switch (list[i].id) {
        case 8:
        case 9:
            if (self->base.hp >= self->base.hpMax) {
                list[i].arg = 1;
            }
            break;
        case 0:
        case 30:
            if (D_005CB000.max <= D_005CB000.cur) {
                list[i].arg = 1;
            }
            break;
        }

        if (self->held != 0) {
            switch (self->held->emNo) {
            case 0x260:
            case 0x264:
            case 0x265:
                switch (list[i].id) {
                case 2:
                case 7:
                case 27:
                    list[i].arg = 1;
                    break;
                }
                break;
            case 0x26A:
                switch (list[i].id) {
                case 2:
                case 7:
                case 25:
                case 27:
                    list[i].arg = 1;
                    break;
                }
                break;
            }
            if ((cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF) == 0) {
                switch (list[i].id) {
                case 2:
                case 4:
                case 7:
                case 25:
                case 27:
                    list[i].arg = 1;
                    break;
                }
            }
        }
    }
    return cActionButton_setCommandList(&D_00568288, 0xD, self->base.mtx, list, num);
}
