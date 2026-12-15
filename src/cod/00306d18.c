/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/espSys.h"

/* *dst = cVec(0, 0, 0, 1), xyz only. A helper because the same two macros
 * written in the loop give 70 for 72 instructions. */
static __inline__ void cVec_setZero(cVec *dst)
{
    cVec tmp;

    CVEC_INIT_XYZ(tmp, 0.0f, 0.0f, 0.0f);
    CVEC_PUT(dst, tmp);
}

/* Reset the pool: each block's x, y and z set to 0, words 0x00-0x13 of every
 * node and of the head, and the slots, cleared, and one node holding all 1000
 * blocks linked after the head. */
__attribute__((section(".text.espMemPool_reset")))
void espMemPool_reset(espMemPool *self)
{
    unsigned int i;
    espMemNode *p;
    espMemNode *node;
    espMemNode *head;

    for (i = 0; i < ESP_MEM_BLOCK_NUM; i++) {
        cVec_setZero(&self->blocks[i]);
    }
    for (i = 0; i < ESP_MEM_NODE_NUM; i++) {
        p = &self->nodes[i];
        p->prev = 0;
        p->next = 0;
        p->used = 0;
        p->unk09 = 0;
        p->refs = 0;
        p->size = 0;
        p->base = 0;
        p->age = 0;
    }
    for (i = 0; i < ESP_MEM_NODE_NUM; i++) {
        self->slots[i] = 0;
    }
    node = func_00306F88(self);
    node->base = (char *)self->blocks; /* (char *): espMemNode.base is a byte pointer */
    node->size = ESP_MEM_BLOCK_NUM;
    head = &self->head;
    head->prev = 0;
    head->used = 0;
    head->unk09 = 0;
    head->refs = 0;
    head->size = 0;
    head->base = 0;
    head->age = 0;
    head->next = node;
    node->prev = head;
}
