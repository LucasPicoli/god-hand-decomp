/* include/godhand/cSubScrWaza.h - cSubScrWaza, the move list of the sub screen.
 *
 * Retail's name: its type info holds "11cSubScrWaza", and func_0016C260 loads the id resource
 * "idsubscrwaza" (D_0041FEA0). func_0016C260 opens the screen. Field names are ours, several of
 * them taken from cSubScrShopMain, which keeps the same things. Offsets are exact.
 */
#ifndef GODHAND_CSUBSCRWAZA_H
#define GODHAND_CSUBSCRWAZA_H

#include "godhand/cIDObj.h"
#include "godhand/cVec.h"
#include "godhand/cGameObj.h"

struct cCamera;

#define WAZA_ID_KIND      5             /* ID set of its displays (0x16C2B8) */
#define WAZA_ENT_NUM      59            /* (0x16C384) */
#define WAZA_SUB_ENT_NUM  39            /* (0x16C3B4) */
#define WAZA_INPUTS       5             /* (0x16C634) */

typedef struct cSubScrWaza {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[WAZA_ENT_NUM];      /* 0x080 */
    char unk16C[0x170 - 0x16C];
    cIDBaseObj subBase;                 /* 0x170 */
    char unk1B8[0x1C0 - 0x1B8];
    cIDBaseEnt *subEnt[WAZA_SUB_ENT_NUM]; /* 0x1C0 */
    unsigned char unk25C;               /* 0x25C */
    unsigned char comboST;              /* 0x25D from cCoreSave_getComboST (0x16C404) */
    char unk25E[0x262 - 0x25E];
    unsigned char unk262;               /* 0x262 */
    char unk263;
    cGameObj *player;                   /* 0x264 */
    char unk268[0x270 - 0x268];
    cVec savedRot;                      /* 0x270 the player's rot when the screen opened */
    struct cCamera *camera;             /* 0x280 the camera manager's subScr */
    char unk284[0x290 - 0x284];
    cIDBaseObj inputBase;               /* 0x290 third display (0x16C2C0) */
    char unk2D8[0x2E0 - 0x2D8];
    short inputTimer[WAZA_INPUTS];      /* 0x2E0 as cSubScrShopMain's */
    char unk2EA[2];
    int input[WAZA_INPUTS];             /* 0x2EC as cSubScrShopMain's */
    short unk300;                       /* 0x300 */
    char unk302[2];
    short unk304;                       /* 0x304 */
} cSubScrWaza;

typedef char cSubScrWaza_subBase_check[(int)&((cSubScrWaza *)0)->subBase == 0x170 ? 1 : -1];
typedef char cSubScrWaza_player_check[(int)&((cSubScrWaza *)0)->player == 0x264 ? 1 : -1];
typedef char cSubScrWaza_inputBase_check[(int)&((cSubScrWaza *)0)->inputBase == 0x290 ? 1 : -1];
typedef char cSubScrWaza_input_check[(int)&((cSubScrWaza *)0)->input == 0x2EC ? 1 : -1];
typedef char cSubScrWaza_unk304_check[(int)&((cSubScrWaza *)0)->unk304 == 0x304 ? 1 : -1];

#endif
