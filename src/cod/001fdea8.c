/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageManage.h"
#include "godhand/globals.h"

/* A slot of the node pools at D_00569B80 and D_0056C380 (0x40 stride); the
 * globals stay char[] in globals.h. */
typedef struct DmgNodePoolSlot {
    cDamageNode node;
    char pad30[0x10];
} DmgNodePoolSlot;

/* The spares' type goes through this inline; storing pool->giveSpare.type and
 * takeSpare.type directly is 53 words, 8 off. */
static __inline__ void set_type(cDamageUnit *u, signed char t)
{
    u->type = t;
}

/* Resets the damage manager's gives, takes, spares and node pools. */
__attribute__((section(".text.func_001FDEA8")))
void func_001FDEA8(cDamageManage *pool)
{
    cDamageGive *give;
    DmgNodePoolSlot *node;
    DmgNodePoolSlot *bigNode;
    /* unsigned counters: int is 53 words, 8 off. */
    unsigned int i;
    unsigned int j;
    unsigned int k;

    /* do-while over the gives: a for loop is 59 words, 6 off. */
    give = pool->give;
    do {
        func_001FCDB8(give);
        give++;
    } while (give < &pool->give[CDAMAGE_GIVE_MAX]);
    for (i = 0; i < CDAMAGE_TAKE_MAX; i++) {
        ResetObjectFields_1FCDE8(&pool->take[i]);
    }
    set_type((cDamageUnit *)&pool->giveSpare, CDAMAGE_TYPE_SPARE);
    set_type((cDamageUnit *)&pool->takeSpare, CDAMAGE_TYPE_SPARE);
    for (j = 0; j < 160; j++) {
        node = &((DmgNodePoolSlot *)D_00569B80)[j];
        ClearFields_20_24_28_30_1FC7F8(node);
        node->node.id = j;
    }
    for (k = 0; k < 512; k++) {
        bigNode = &((DmgNodePoolSlot *)D_0056C380)[k];
        ClearFields_20_24_28_30_1FC7F8(bigNode);
        bigNode->node.id = k;
    }
}
