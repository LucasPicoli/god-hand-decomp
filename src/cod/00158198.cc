/* sn-2.95.3-136 matched TU. */
/* func_00158198, 240 bytes: put every part of the model back in the script's base pose: position
 * from the part table, zero rotation and unit scale, except where the part's flags keep them. */
#include "godhand/cModelSetup.h"
#include "godhand/vecInline.h"

__attribute__((section(".text.func_00158198")))
void func_00158198(cModel *self)
{
    cParts *part;
    int i;

    if (self->next != 0) {
        /* The first mesh descriptor, then the table's header at its dataOfs. Both offsets are
         * added as integers (0x1581C0, 0x1581C8); either as a char pointer is 9 words off. */
        const cMeshInfo *mesh = (const cMeshInfo *)(((cModelScript *)self->script)->meshOfs[0]
                                                    + (int)self->script);
        /* (cScrHeader *), (int): the integer sum above, as an address */
        ScrHeaderRef table((cScrHeader *)(mesh->dataOfs + (int)mesh));

        i = 0;
        for (part = self->next; part != 0; part = part->next, i++) {
            /* "== 0": written as !(...) this first test is 3 words off */
            if ((part->partFlags & CPARTS_NO_MOTION) == 0) {
                const cPartEntry *ent = table.part(i);

                if ((part->partFlags & CPARTS_NO_MOTION_POS) == 0) {
                    /* the three stores written in place: 58 for 60 instructions */
                    vec3_set(&part->trans.x, ent->pos[0], ent->pos[1], ent->pos[2]);
                    cVec_copy3(part->anchor, &part->trans);
                }
                /* the rotation bit is read through byte 0x155 (lbu 0x15823C), see cModel.h;
                 * read as the word it is 3 words off */
                if ((((unsigned char *)&part->partFlags)[1] & (CPARTS_NO_MOTION_ROT >> 8)) == 0) {
                    part->rot.x = part->rot.y = part->rot.z = 0.0f;
                }
                if ((part->partFlags & CPARTS_NO_MOTION_SCALE) == 0) {
                    part->scale.x = part->scale.y = part->scale.z = 1.0f;
                }
            }
        }
    }
}
