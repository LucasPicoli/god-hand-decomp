/* sn-2.95.3-136 matched TU. */
#include "godhand/cWorldLight.h"
#include "godhand/cIDManager.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/newlibStdlib.h"
#include "godhand/newlibString.h"

/* Loads the light file of the room pack into stage: its tag, then eight times a preset's settings,
 * a fog table (kept in the file, stage only points at it), a light count and that many lights,
 * which go to an array allocated for a preset that has none. Returns 1; 0 when the file is empty
 * (D_0044D250 is ""), its tag is not D_0044D258, or an allocation fails. There is no test for a
 * pack without the file. The file is not aligned: everything is copied with memcpy. */
__attribute__((section(".text.LightData_Load")))
int LightData_Load(cWorldLightStage *stage)
{
    char *file;
    char *p;
    int i;
    int j;
    int ok;

    file = SearchData(GAMEWORK_AT(pack), D_0044D248, 0);
    ok = 0;
    i = 0;
    p = file;
    if (p != 0 && func_003A5678(p, D_0044D250) == 0) {
        return 0;
    }
    memcpy(&stage->tag, p, sizeof(stage->tag));
    if (func_003A50B4(&stage->tag, D_0044D258, sizeof(stage->tag)) != 0) {
        goto end;   /* returns ok (0x2D6AF0), not a 0 */
    }
    p = file + sizeof(stage->tag);
    for (;; i++) {
        /* the test and ok = 1 stand together at the loop's end, which retail enters at the test
         * (0x2D6AF4, 0x2D6D44 to 0x2D6D50); with the test in the for and ok = 1 after the loop,
         * 200 instructions for 199 */
        if (i >= WORLDLIGHT_PRESET_NUM) {
            ok = 1;
            break;
        }
        memcpy(&stage->preset[i], p, WORLDLIGHT_SETTINGS_SIZE);
        p += WORLDLIGHT_SETTINGS_SIZE;
        /* (cWorldLightSlot *): the file's bytes at p are the table */
        stage->slot[i] = (cWorldLightSlot *)p;
        p += sizeof(stage->slot[i]->num) + WORLDLIGHT_SLOT_ENT_NUM * sizeof(cWorldLightSlotEnt);
        memcpy(&stage->preset[i].lightNum, p, sizeof(stage->preset[i].lightNum));
        p += sizeof(stage->preset[i].lightNum);
        if (stage->preset[i].lights == 0 && stage->preset[i].lightNum > 0) {
            stage->preset[i].lights = _MemoryAlloc(
                stage->preset[i].lightNum * sizeof(cWorldLightRec), 0x10, &D_00754220);
            if (stage->preset[i].lights == 0) {
                break;
            }
        }
        for (j = 0; j < stage->preset[i].lightNum; j++) {
            memcpy(&stage->preset[i].lights[j], p, sizeof(cWorldLightRec));
            p += sizeof(cWorldLightRec);
        }
    }
end: /* with return 0 in place of the goto, 1 word differs (of 199) */
    return ok;
}
