/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/scrollLayer.h"
#include "godhand/Slot1.h"

extern int cModel_setMeshDisplay(void *model, char *name, int on);

/* Costume hook for the objects with actor id 0x605 and 0x607: from costume 0x10 on, hide the first part mesh (and show the second one on 0x605). */
#define ACTOR_ID_COSTUME_A   0x605
#define ACTOR_ID_COSTUME_B   0x607
#define COSTUME_PART_MIN     0x10

typedef struct CostumeObj {
    char unk000[0x2FE];
    unsigned short actorId;             /* 0x2FE */
} CostumeObj;





__attribute__((section(".text.CostumeObj_applyPartMeshes")))
void CostumeObj_applyPartMeshes(CostumeObj *self, int unused, int costume)
{
    if (self == 0) {
        return;
    }
    switch (self->actorId) {
    case ACTOR_ID_COSTUME_A:
        if (costume >= COSTUME_PART_MIN) {
            cModel_setMeshDisplay(self, D_0044A9B0, 0);
            cModel_setMeshDisplay(self, D_0044A9B8, 1);
        }
        break;
    case ACTOR_ID_COSTUME_B:
        if (costume >= COSTUME_PART_MIN) {
            cModel_setMeshDisplay(self, D_0044A9B0, 0);
        }
        break;
    }
}

/* Show or hide the four scroll layers of a slot machine mark; showing also sets the mark's flag word (bit 15 start lit, bit 14 on). */


__attribute__((section(".text.Slot2_setMarkLayers")))
void Slot2_setMarkLayers(Slot1 *self, int show, int startLit)
{
    self->markFlag[5] = 0;
    if (startLit) {
        self->markFlag[5] = SLOT1_MARK_ARMED;
    }
    if (show) {
        self->markFlag[5] = self->markFlag[5] | SLOT1_MARK_ON;
        displayScrollLayer(self->layer[0xC], 1);
        displayScrollLayer(self->layer[0x1F], 1);
        displayScrollLayer(self->layer[0x1D], 1);
        displayScrollLayer(self->layer[0x1E], 1);
    } else {
        displayScrollLayer(self->layer[0xC], 0);
        displayScrollLayer(self->layer[0x1F], 0);
        displayScrollLayer(self->layer[0x1D], 0);
        displayScrollLayer(self->layer[0x1E], 0);
    }
}
