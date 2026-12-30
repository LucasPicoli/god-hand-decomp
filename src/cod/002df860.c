/* sn-2.95.3-136 */
#include "godhand/cEm00.h"
#include "godhand/sceVu0.h"
#include "godhand/cloth.h"
#include "godhand/cEmLinked.h"
#include "godhand/mtx.h"

#define EM_CLOTH_DRIFT_FIRST  0x270     /* enemy numbers 0x270..0x274 */
#define EM_CLOTH_DRIFT_LAST   0x274

/* Steps an enemy's cloth; enemies 0x270 to 0x274 first get a small push turned to their heading. */
__attribute__((section(".text.EmClothMove")))
void EmClothMove(int emNo, cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth)
{
    float mtx[4][4];
    cVec drift;

    if (self == 0 || pen == 0 || cloth == 0) {
        return;
    }
    cVec_zero(&drift);
    if (emNo <= EM_CLOTH_DRIFT_LAST) {
        if (emNo >= EM_CLOTH_DRIFT_FIRST) {
            /* (float *): mtx is a float array here; MtxInitRotY takes a float * */
            MtxInitRotY((float *)mtx, self->rot.y);
            drift.x = 0.02f;
            drift.y = 0.02f;
            drift.z = -0.02f;
            cVec_applyMatrix(&drift, mtx);
            cVec_copy3(&cloth->drift, &drift);
        }
    }
    PenClothMove(self, cloth, pen);
}
