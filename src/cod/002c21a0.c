/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cScenario.h"
#include "godhand/globals.h"
#include "godhand/gameWork.h"
#include "godhand/cRoomSave.h"

typedef struct FlagCmd {
    unsigned char kind;                 /* 0x00 0 = D_00747A8C, 2 = the save record */
    unsigned char on;                   /* 0x01 1 = set, else clear */
    unsigned short bit;                 /* 0x02 0..63 */
} FlagCmd;

/* The record passed in: the command is at 0x5C (addiu at 0x2C21BC). */
typedef struct FlagEvent {
    char unk00[0x5C];
    FlagCmd cmd;                        /* 0x5C */
} FlagEvent;

/* Set (on is 1) or clear bit 0..63, high bit first. Kind 0 works on the words
 * at D_00747A8C. Kind 2 works on the save record's words at 0x14, and only when
 * D_003C26C0 has a row for the current room (lhu at 0x2C2274) with a page. Other
 * kinds and bits past 63 do nothing. Always returns 0. */
__attribute__((section(".text.func_002C21A0")))
int func_002C21A0(FlagEvent *ev)
{
    FlagCmd *cmd = &ev->cmd;
    cRoomSaveRow *row;

    switch (cmd->kind) {
    case 0: {
        int bit = cmd->bit;

        /* (unsigned int)bit: retail shifts with srl; without the casts 4 words differ (of 99).
         * The range test is in each arm: with one test around the if, 97 for 99 instructions,
         * and with case 2 merged the same way, 93. */
        if (cmd->on == 1) {
            if (bit < 0x40)
                D_00747A8C[(unsigned int)bit >> 5] |= 0x80000000U >> (bit & 0x1F);  /* srl */
        } else {
            if (bit < 0x40)
                D_00747A8C[(unsigned int)bit >> 5] &= ~(0x80000000U >> (bit & 0x1F));  /* srl */
        }
        break;
    }
    case 1:
        break;
    case 2:
        row = func_002C5028(D_003C2F84, GAMEWORK_AT(room));
        if (row == 0)
            break;
        if (row->page == ROOMSAVE_NO_PAGE)
            break;
        /* words is bound inside the test: indexing &flags directly is 96 for 99. */
        if (cmd->on == 1) {
            int bit = cmd->bit;

            if (bit < 0x40) {
                unsigned int *words = &D_00569B70.data->flags;

                words[(unsigned int)bit >> 5] |= 0x80000000U >> (bit & 0x1F);  /* srl */
            }
        } else {
            int bit = cmd->bit;

            if (bit < 0x40) {
                unsigned int *words = &D_00569B70.data->flags;

                words[(unsigned int)bit >> 5] &= ~(0x80000000U >> (bit & 0x1F));  /* srl */
            }
        }
        break;
    }
    return 0;
}
