/* include/godhand/cIDScreen4.h - cCockPlBar, the player bar: four cIDBase displays, the main one at
 * 0x000 and three more at 0xE0, 0x190 and 0x210. Setup builds one pointer table of display entries
 * for each of the first three (18, 19 and 12 entries), restarts the animation of the main display
 * and of the last one, and stores the game level. The class name is the string after its method
 * table D_0041E620, whose entries are cIDScreen4_initialize (0x141B18), func_00141CE8 and
 * func_001430E8 among others; the constructor stores that table in DispMgr.plBar (0x141754).
 * Offsets are exact; fields nobody has named stay as unkNN padding.
 */
#ifndef GODHAND_CIDSCREEN4_H
#define GODHAND_CIDSCREEN4_H

#include "godhand/cIDBase.h"

struct DispMgrSubMethod;

#define PLBAR_ENT_NUM        18         /* entries of the main display */
#define PLBAR_GAUGE_ENT_NUM  19         /* entries of the display at 0xE0 */
#define PLBAR_FRAME_ENT_NUM  12         /* entries of the display at 0x190 */
#define PLBAR_GOD_ITEM_NUM   6          /* god-item marks: gaugeEnt[0] to [5] */
#define PLBAR_HEAT_MARK_ENT  13         /* gaugeEnt[] index of the first of six heat marks */
#define PLBAR_LEVEL_ENT      12         /* ent[] index of the first game-level mark */

typedef struct cCockPlBar {
    cIDBaseObj base;                    /* 0x000 main display */
    char unk048[0x77 - 0x48];
    unsigned char noMove;               /* 0x077 as DispMgrSub's, with the next two */
    unsigned char noTrans;              /* 0x078 */
    char unk079[0x80 - 0x79];
    struct DispMgrSubMethod *vt;        /* 0x080 */
    char unk084[0x90 - 0x84];
    unsigned int flags;                 /* 0x090 bit 24 set by cHeatSys_AddHeatGage at 120 heat;
                                         * cleared on reset */
    int vital;                          /* 0x094 the vital shown last frame (0x1420F4) */
    cIDBaseEnt *ent[PLBAR_ENT_NUM];     /* 0x098 */
    cIDBaseObj gauge;                   /* 0x0E0 */
    char unk128[0x130 - 0x128];
    cIDBaseEnt *gaugeEnt[PLBAR_GAUGE_ENT_NUM];      /* 0x130 */
    unsigned short level;               /* 0x17C from cCoreSave_getGameLevel; 0-based after the
                                         * reset (lhu at 0x141DD0) */
    char unk17E[0x180 - 0x17E];
    float levelProgress;                /* 0x180 from cCoreSave_getLevelProgress (0x1432D8);
                                         * cleared on reset */
    char unk184[0x190 - 0x184];
    cIDBaseObj frame;                   /* 0x190 */
    char unk1D8[0x1E0 - 0x1D8];
    cIDBaseEnt *frameEnt[PLBAR_FRAME_ENT_NUM];      /* 0x1E0 */
    cIDBaseObj extra;                   /* 0x210 */
    char unk258[0x260 - 0x258];
    unsigned char godItemNum;           /* 0x260 */
    char unk261[0x264 - 0x261];
    float heat;                         /* 0x264 */
    float heatShown;                    /* 0x268 */
    unsigned char unk26C;               /* 0x26C cleared at setup */
    unsigned char unk26D;               /* 0x26D set to 1 at setup */
    unsigned char heatAlpha;            /* 0x26E the heat flash's alpha, 0..0x4C (0x1425D0) */
    unsigned char unk26F;               /* 0x26F cleared on reset */
    int heatSe;                         /* 0x270 the heat-rising sound's handle (0x142750) */
    char unk274[0x280 - 0x274];
} cCockPlBar;                           /* 0x280 */

#define PLBAR_OFFSET(field) ((int)&((cCockPlBar *)0)->field)
typedef char cCockPlBar_size_check[(sizeof(cCockPlBar) == 0x280) ? 1 : -1];
typedef char cCockPlBar_chk_noMove[PLBAR_OFFSET(noMove) == 0x77 ? 1 : -1];
typedef char cCockPlBar_chk_vt[PLBAR_OFFSET(vt) == 0x80 ? 1 : -1];
typedef char cCockPlBar_chk_flags[PLBAR_OFFSET(flags) == 0x90 ? 1 : -1];
typedef char cCockPlBar_chk_ent[PLBAR_OFFSET(ent) == 0x98 ? 1 : -1];
typedef char cCockPlBar_chk_gauge[PLBAR_OFFSET(gauge) == 0xE0 ? 1 : -1];
typedef char cCockPlBar_chk_gaugeEnt[PLBAR_OFFSET(gaugeEnt) == 0x130 ? 1 : -1];
typedef char cCockPlBar_chk_level[PLBAR_OFFSET(level) == 0x17C ? 1 : -1];
typedef char cCockPlBar_chk_levelProgress[PLBAR_OFFSET(levelProgress) == 0x180 ? 1 : -1];
typedef char cCockPlBar_chk_frame[PLBAR_OFFSET(frame) == 0x190 ? 1 : -1];
typedef char cCockPlBar_chk_frameEnt[PLBAR_OFFSET(frameEnt) == 0x1E0 ? 1 : -1];
typedef char cCockPlBar_chk_extra[PLBAR_OFFSET(extra) == 0x210 ? 1 : -1];
typedef char cCockPlBar_chk_godItemNum[PLBAR_OFFSET(godItemNum) == 0x260 ? 1 : -1];
typedef char cCockPlBar_chk_heat[PLBAR_OFFSET(heat) == 0x264 ? 1 : -1];
typedef char cCockPlBar_chk_unk26C[PLBAR_OFFSET(unk26C) == 0x26C ? 1 : -1];
typedef char cCockPlBar_chk_unk26F[PLBAR_OFFSET(unk26F) == 0x26F ? 1 : -1];

/* Draw the bar: the level progress arc and the displays (001430e8.cc). */
void func_001430E8(cCockPlBar *self);

#endif
