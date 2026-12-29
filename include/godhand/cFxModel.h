/* include/godhand/cFxModel.h - the effect node that owns a model object. cFxModel_setup
 * (002f43e8.c) fills it; func_002F4290 creates the model. */
#ifndef GODHAND_CFXMODEL_H
#define GODHAND_CFXMODEL_H

#include "godhand/cNode.h"
#include "godhand/cGameObj.h"

typedef struct FxModelNode {
    cNode base;                         /* 0x000 */
    char unk0F4[0x104 - 0xF4];
    int effFlags;                       /* 0x104 copied into the effect parameter (0x2F4394) */
    char unk108[0x23A - 0x108];
    short effKind;                      /* 0x23A (0x2F43AC) */
    unsigned short effNo;               /* 0x23C (0x2F43B4) */
    char unk23E[0x2B0 - 0x23E];
    cGameObj *model;                    /* 0x2B0 */
    int modelNo;                        /* 0x2B4 (0x2F42AC) */
    char unk2B8[0x2DC - 0x2B8];
    unsigned char effect;               /* 0x2DC non-zero: start an effect on it (0x2F4304) */
    char unk2DD[3];
    float size;                         /* 0x2E0 the effect's size (0x2F439C) */
} FxModelNode;

typedef char FxModelNode_chk_effFlags[(int)&((FxModelNode *)0)->effFlags == 0x104 ? 1 : -1];
typedef char FxModelNode_chk_effKind[(int)&((FxModelNode *)0)->effKind == 0x23A ? 1 : -1];
typedef char FxModelNode_chk_model[(int)&((FxModelNode *)0)->model == 0x2B0 ? 1 : -1];
typedef char FxModelNode_chk_effect[(int)&((FxModelNode *)0)->effect == 0x2DC ? 1 : -1];
typedef char FxModelNode_chk_size[(int)&((FxModelNode *)0)->size == 0x2E0 ? 1 : -1];

/* The messages for a missing model and for a failed model setup. */
extern char D_0044F110[];
extern char D_0044F130[];

/* Create the node's model object and, when effect is set, start an effect on it; 0 on failure. */
int func_002F4290(FxModelNode *self);

#endif /* GODHAND_CFXMODEL_H */
