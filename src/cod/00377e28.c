/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibString.h"
#include "godhand/SndEntry.h"
#include "godhand/SndSlot.h"
#include "godhand/sndBank.h"

__attribute__((section(".text.func_00377E28")))
void func_00377E28(void) {
    int i;

    func_003A52F0(D_0076EA50, 0, sizeof(SndBank) * 48);
    func_003A52F0(D_0076F050, 0, sizeof(SndVoice) * SND_VOICE_NUM);
    func_003A52F0(D_00770850, 0, sizeof(D_00770850));

    for (i = SND_VOICE_NUM - 1; i >= 0; i--) {
        D_0076F050[i].workId = i;
    }
    for (i = SND_SLOT_NUM - 1; i >= 0; i--) {
        D_00770850[i].workId = i;
    }
}
