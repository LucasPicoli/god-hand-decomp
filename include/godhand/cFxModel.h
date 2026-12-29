/* include/godhand/cFxModel.h - the effect node that owns a model object. cFxModel_setup
 * (002f43e8.c) fills it; func_002F4290 creates the model. */
#ifndef GODHAND_CFXMODEL_H
#define GODHAND_CFXMODEL_H

#include "godhand/cNode.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjGround.h"
#include "godhand/espSys.h"

/* The head of a texture motion. */
typedef struct cObjTexMotion {
    char unk00[4];
    unsigned short frames;              /* 0x04 */
} cObjTexMotion;

/* The model object the node owns: cObjBase, then the texture motion it plays. */
typedef struct FxModelObj {
    COBJBASE_FIELDS
    cObjTexMotion *tex;                 /* 0x4D0 0 for none */
    char texOn;                         /* 0x4D4 1 once tex is set (0x2F46E8) */
} FxModelObj;

/* FxModelNode.flags bits, from cFxModel_setup. */
#define FXMODEL_F_BLEND_A  0x2000       /* these two pick the model's drawKind and id */
#define FXMODEL_F_BLEND_B  0x4000
#define FXMODEL_F_NO_ZTEST 0x80000      /* the meshes get TEST value 0x51011 */
#define FXMODEL_F_BIT30    0x40000000   /* cleared at set-up */

typedef struct FxModelNode {
    cNode base;                         /* 0x000 */
    char unk0F4[0x102 - 0xF4];
    unsigned char unk102;               /* 0x102 printed when alphaMode is bad (0x2F4600) */
    char unk103;
    int effFlags;                       /* 0x104 copied into the effect parameter (0x2F4394) */
    char unk108[0x110 - 0x108];
    espSpawn *rec;                      /* 0x110 the record it was spawned from */
    char unk114[0x11C - 0x114];
    int flags;                          /* 0x11C FXMODEL_F_* */
    cObjLink *link;                     /* 0x120 0 when none */
    char unk124[0x188 - 0x124];
    float color[4];                     /* 0x188 copied to the model's tint */
    char unk198[0x220 - 0x198];
    unsigned int seed;                  /* 0x220 of the blend rate's random part */
    char unk224[0x23A - 0x224];
    short effKind;                      /* 0x23A (0x2F43AC) */
    unsigned short effNo;               /* 0x23C (0x2F43B4) */
    char unk23E[0x247 - 0x23E];
    unsigned char alphaMode;            /* 0x247 0 to 8: the meshes' GS ALPHA value */
    char unk248[0x24C - 0x248];
    unsigned char fadeLen;              /* 0x24C */
    unsigned char fadePos;              /* 0x24D */
    char unk24E[0x2B0 - 0x24E];
    FxModelObj *model;                  /* 0x2B0 */
    int modelNo;                        /* 0x2B4 (0x2F42AC) */
    int motionNo;                       /* 0x2B8 from 1, 0 for none */
    char unk2BC[4];
    float blendRate;                    /* 0x2C0 added to blend each frame */
    float rateRate;                     /* 0x2C4 added to blendRate each frame */
    float blendInit;                    /* 0x2C8 */
    float blendRateRand;                /* 0x2CC added to the field 0xC before it at set-up */
    float rateRateRand;                 /* 0x2D0 */
    float blendRand;                    /* 0x2D4 times a random number in -1..1 */
    float blend;                        /* 0x2D8 0..1, the place in the texture motion */
    unsigned char effect;               /* 0x2DC non-zero: start an effect on it (0x2F4304) */
    char unk2DD[3];
    float size;                         /* 0x2E0 the effect's size (0x2F439C) */
} FxModelNode;

typedef char FxModelNode_chk_effFlags[(int)&((FxModelNode *)0)->effFlags == 0x104 ? 1 : -1];
typedef char FxModelNode_chk_effKind[(int)&((FxModelNode *)0)->effKind == 0x23A ? 1 : -1];
typedef char FxModelNode_chk_model[(int)&((FxModelNode *)0)->model == 0x2B0 ? 1 : -1];
typedef char FxModelObj_chk_tex[(int)&((FxModelObj *)0)->tex == 0x4D0 ? 1 : -1];
typedef char FxModelNode_chk_link[(int)&((FxModelNode *)0)->link == 0x120 ? 1 : -1];
typedef char FxModelNode_chk_fadeLen[(int)&((FxModelNode *)0)->fadeLen == 0x24C ? 1 : -1];
typedef char FxModelNode_chk_blend[(int)&((FxModelNode *)0)->blend == 0x2D8 ? 1 : -1];
typedef char FxModelNode_chk_effect[(int)&((FxModelNode *)0)->effect == 0x2DC ? 1 : -1];
typedef char FxModelNode_chk_size[(int)&((FxModelNode *)0)->size == 0x2E0 ? 1 : -1];

/* The messages for a missing model and for a failed model setup. */
extern char D_0044F110[];
extern char D_0044F130[];
/* cFxModel_setup's, for a bad alphaMode and a missing texture motion. */
extern char D_0044F150[];
extern char D_0044F178[];

/* Create the node's model object and, when effect is set, start an effect on it; 0 on failure. */
int func_002F4290(FxModelNode *self);
/* Set the node and its model up from its spawn record and param; 0 on failure (002f43e8.c). */
int cFxModel_setup(FxModelNode *self, cEffectParam *param);
/* The node's step (002f48a8.c). */
void cObjBlend_stepBlendAndSync(FxModelNode *self);

#endif /* GODHAND_CFXMODEL_H */
