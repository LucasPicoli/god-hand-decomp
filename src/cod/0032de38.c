/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"


__attribute__((section(".text.aixp_SetReloadTime")))
void aixp_SetReloadTime(AixpHn *hn, float time) {
    hn->unk1E4 = time;
    Obj33F8_Tramp_0033B658_FC70();
    if (func_0032DC90(hn) == AIXP_STAT_PLAYING) {
        aixp_set_reload_time_sub(hn);
    }
    Obj33F8_Tramp_0033B670_FC88();
}
