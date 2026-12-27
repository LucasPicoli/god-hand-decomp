/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cCollisionSolid.h"

#define RAY_HEIGHT      0.5f
#define RAY_MARGIN      0.5f
#define RAY_GOTO_KIND   0xE     /* cEm00_setGoto's kind, stored to hitKind */
#define RAY_SLIDE_TIME  120.0f
#define CHKLINE_MASK    7       /* ChkLine's fifth argument */

/* Tests up to three lines in the player's facing: straight ahead, then toward +x, then toward -x,
 * each from half height over the player to reach + 0.5 along z (the last two also that far in x).
 * On the first line ChkLine finds clear it sets CEM00_FLAG2_RAY_GOTO, zeroes unk16E0, sends self
 * toward that line's end and returns 1; returns 0 when all three hit. */
__attribute__((section(".text.func_00273960")))
int func_00273960(cEm00 *self, float reach)
{
    float m[16];
    cVec from;
    cVec to;
    float len;

    VU0_SQC2_VF0_MEM(&from, 0);
    VU0_SQC2_VF0_MEM(&to, 0);
    MtxInitRotY(m, Getplayer()->rot.y);
    /* Field stores, not vec3_set: with it for all six, 61 words differ. */
    from.x = 0;
    from.y = RAY_HEIGHT;
    from.z = 0;
    cVec_applyMatrix(&from, m);
    VU0_VADD_XYZ_IP(&from, 0, Getplayer()->pos);
    len = reach + RAY_MARGIN;
    to.x = 0;
    to.y = RAY_HEIGHT;
    to.z = len;
    cVec_applyMatrix(&to, m);
    VU0_VADD_XYZ_IP(&to, 0, Getplayer()->pos);
    if (ChkLine(&from, &to, 0, 0, CHKLINE_MASK, 0, 0, 0, 0, 0, 0, 0, 1) == 0) {
        self->emFlags2 |= CEM00_FLAG2_RAY_GOTO;
        self->unk16E0 = 0;
        cEm00_setGoto(self, &to, RAY_GOTO_KIND, 1, RAY_SLIDE_TIME);
        return 1;
    }
    from.x = 0;
    from.y = RAY_HEIGHT;
    from.z = 0;
    cVec_applyMatrix(&from, m);
    VU0_VADD_XYZ_IP(&from, 0, Getplayer()->pos);
    to.x = len;
    to.y = RAY_HEIGHT;
    to.z = len;
    cVec_applyMatrix(&to, m);
    VU0_VADD_XYZ_IP(&to, 0, Getplayer()->pos);
    if (ChkLine(&from, &to, 0, 0, CHKLINE_MASK, 0, 0, 0, 0, 0, 0, 0, 1) == 0) {
        self->emFlags2 |= CEM00_FLAG2_RAY_GOTO;
        self->unk16E0 = 0;
        cEm00_setGoto(self, &to, RAY_GOTO_KIND, 1, RAY_SLIDE_TIME);
        return 1;
    }
    from.x = 0;
    from.y = RAY_HEIGHT;
    from.z = 0;
    cVec_applyMatrix(&from, m);
    VU0_VADD_XYZ_IP(&from, 0, Getplayer()->pos);
    /* -reach - RAY_MARGIN, not -len: retail negates reach and subtracts (0x273B58, 0x273B70);
     * with -len, 178 for 181 instructions. */
    to.x = -reach - RAY_MARGIN;
    to.y = RAY_HEIGHT;
    to.z = len;
    cVec_applyMatrix(&to, m);
    VU0_VADD_XYZ_IP(&to, 0, Getplayer()->pos);
    if (ChkLine(&from, &to, 0, 0, CHKLINE_MASK, 0, 0, 0, 0, 0, 0, 0, 1) == 0) {
        self->emFlags2 |= CEM00_FLAG2_RAY_GOTO;
        self->unk16E0 = 0;
        cEm00_setGoto(self, &to, RAY_GOTO_KIND, 1, RAY_SLIDE_TIME);
        return 1;
    }
    return 0;
}
