/* sn-2.95.3-136 matched TU. */
/* C++: each arm holds the mesh's header and a record in classes of their own. Retail keeps both
 * pointers on the stack, the header below the record in the first arm (0x148D8C, 0x148DD4) and
 * above it in the second (0x148E3C, 0x148E7C), which is how SN C++ hands the first arm's slots out
 * again. The classes are our guess: with plain pointers, 107 for 115 instructions. */
extern "C" {

#include "godhand/gameWork.h"
#include "godhand/mdlPkt.h"
#include "godhand/pack.h"
#include "godhand/ResPack.h"
#include "godhand/texBank.h"

/* Give each of self's packets in this frame's buffer the TEX0 value of its record's texture. With
 * CMODEL_NODE_TEX_BY_NAME, texture number n is entry n among the "T32" and "TM2" entries of the
 * pack at D_007474A0.unk5FC; without it, it is entry n of that pack. Records numbered 0xFF are
 * left alone. Nothing happens while there is no pack. */
__attribute__((section(".text.func_00148D30")))
void func_00148D30(cModelNode *self, int type)
{
    int i;
    int flag;

    if (D_007474A0.unk5FC == 0) {
        return;
    }
    if (self->dispFlags & CMODEL_NODE_TEX_BY_NAME) {
        ScrHeaderRef data(self->data);
        int n = data.hdr->recNum;

        flag = D_007474A0.frame & 1;
        for (i = 0; i < n; i++) {
            /* (int), (MdlRec *): the record is at its offset from the header */
            MdlRecRef r((MdlRec *)(data.hdr->recOfs[i] + (int)data.hdr));
            int id = r.rec->texNo;

            if (id != 0xFF) {
                /* (ResPack *): the pack is read by entry name on this arm */
                int tex = func_00151398(D_004664A0,
                                        SearchDataByTwoNames((ResPack *)D_007474A0.unk5FC,
                                                             D_0041EA50, D_0041EA58, id),
                                        type);
                PktQw *pkt = self->recPkt[flag][i];    /* loaded before the call (0x148E08) */

                pkt[2].ad.data = func_00151368(D_004664A0, tex);
            }
        }
    } else {
        ScrHeaderRef data(self->data);
        int n = data.hdr->recNum;

        flag = D_007474A0.frame & 1;
        for (i = 0; i < n; i++) {
            /* (int), (MdlRec *): the record is at its offset from the header */
            MdlRecRef r((MdlRec *)(data.hdr->recOfs[i] + (int)data.hdr));
            int id = r.rec->texNo;

            if (id != 0xFF) {
                /* (Pack *): the pack is read by entry index on this arm; (unsigned int): the
                 * entry's address is the texture's name for func_00151398 */
                int tex = func_00151398(D_004664A0,
                                        (unsigned int)cIDBase_getSlotPtr(
                                            D_004664A0, (Pack *)D_007474A0.unk5FC, id),
                                        type);
                PktQw *pkt = self->recPkt[flag][i];    /* loaded before the call (0x148EA8) */

                pkt[2].ad.data = func_00151368(D_004664A0, tex);
            }
        }
    }
}

}
