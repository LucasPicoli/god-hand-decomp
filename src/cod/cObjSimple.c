/* TU: cObjSimple - recovered C++ class. */
#include "godhand/cObjSimple.h"
#include "godhand/cloth.h"
#include "include_asm.h"

extern void func_002DF938(void *a0, void *a1);

/* Start the cloth pendulum `id` on this prop; copy its anchor into `a2` when given. */
__attribute__((section(".text.cObjSimple_SetPendulum")))
void cObjSimple_SetPendulum(cObjSimple *self, int id, void *a2) {
    self->pendulumId = id;
    self->pendulumOn = 1;
    EmClothInit(id, (cObj *)self, (PEN_INFO *)self->pendulumData, (CLOTH_INFO *)self->clothAnchor);
    if (a2) {
        func_002DF938(a2, self->clothAnchor);
    }
}
