/* include/godhand/cSubScrShopMain.h - the skill shop's main sub-screen.
 *
 * cSubScrShopMain is retail's name (its type-info function func_0016C1E8
 * registers "15cSubScrShopMain"). An id display object (cIDObj head, id
 * resource "idskillshop") with a second display at 0xD0 and the combo input
 * display at 0x210. cSubScrShopMain_open opens it: it takes the sub-screen
 * camera and saves the player's rot in savedRot.
 *
 * func_001612C8 builds it in place inside cSubScr at 0xC40 (addiu at
 * 0x1613C0): the vtable D_0041FDF8 at 0x70, cIDBase at 0xD0 and 0x210, and
 * savedRot zeroed. cSubScr.unkEDC follows at 0xEDC, so the record is at most
 * 0x29C bytes; unk286 puts its end at 0x287 or later. Field names are ours,
 * taken from the methods that read and write them.
 */
#ifndef GODHAND_CSUBSCRSHOPMAIN_H
#define GODHAND_CSUBSCRSHOPMAIN_H

#include "godhand/cIDObj.h"
#include "godhand/cGameObj.h"
#include "godhand/cCamManager.h"

#define SHOP_ENT_NUM     19             /* entries of the main display */
#define SHOP_SUB_ENT_NUM 37             /* entries of subBase */
#define SHOP_INPUTS      5              /* combo inputs shown at once */
#define SHOP_ID_KIND     10             /* the shop's id set */

typedef struct cSubScrShopMain {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[SHOP_ENT_NUM];      /* 0x080 */
    char unkCC[0xD0 - 0xCC];
    cIDBaseObj subBase;                 /* 0x0D0 */
    char unk118[0x120 - 0x118];
    cIDBaseEnt *subEnt[SHOP_SUB_ENT_NUM]; /* 0x120 */
    unsigned char unk1B4;               /* 0x1B4 */
    char unk1B5[0x1D0 - 0x1B5];
    short unk1D0;                       /* 0x1D0 */
    short unk1D2;                       /* 0x1D2 */
    unsigned char unk1D4;               /* 0x1D4 */
    char unk1D5[0x1D8 - 0x1D5];
    cGameObj *player;                   /* 0x1D8 */
    cGameObj *jacket;                   /* 0x1DC */
    struct cCamera *camera;             /* 0x1E0 the camera manager's subScr */
    char unk1E4[0x1F0 - 0x1E4];
    cVec savedRot;                      /* 0x1F0 the player's rot when the screen opened */
    char unk200[0x210 - 0x200];
    cIDBaseObj inputBase;               /* 0x210 entry 0 drawn once per shown input */
    char unk258[0x260 - 0x258];
    short inputTimer[SHOP_INPUTS];      /* 0x260 frames each shown input stays up */
    char unk26A[2];
    int input[SHOP_INPUTS];             /* 0x26C input shown in each slot */
    char unk280[0x282 - 0x280];
    short unk282;                       /* 0x282 */
    char unk284[0x286 - 0x284];
    unsigned char unk286;               /* 0x286 */
} cSubScrShopMain;

typedef char cSubScrShopMain_subBase_check[(int)&((cSubScrShopMain *)0)->subBase == 0xD0 ? 1 : -1];
typedef char
    cSubScrShopMain_savedRot_check[(int)&((cSubScrShopMain *)0)->savedRot == 0x1F0 ? 1 : -1];
typedef char
    cSubScrShopMain_inputBase_check[(int)&((cSubScrShopMain *)0)->inputBase == 0x210 ? 1 : -1];
typedef char cSubScrShopMain_input_check[(int)&((cSubScrShopMain *)0)->input == 0x26C ? 1 : -1];
typedef char cSubScrShopMain_unk286_check[(int)&((cSubScrShopMain *)0)->unk286 == 0x286 ? 1 : -1];

#endif
