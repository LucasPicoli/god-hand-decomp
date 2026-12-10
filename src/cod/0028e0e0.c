/* sn-2.95.3-136 matched TU. */

#include "godhand/cEma2.h"
#include "godhand/cEmManage.h"
#include "godhand/motion.h"
#include "godhand/vu0.h"

/* The save record as this setup reads it: a clear-flag word at 0x14 whose
 * bit per enemy kind says the kind was already cleared. */
typedef struct ClearRec {
    char unk00[0x14];
    unsigned char clear14;              /* 0x14 */
    unsigned char clear15;              /* 0x15 */
} ClearRec;

typedef struct ClearRecW {
    char unk00[0x14];
    int word14;                         /* 0x14 */
} ClearRecW;

extern ClearRec *D_00569B70;
extern unsigned short D_00747A50;
extern char D_007419A0[];
extern char D_003C3F68[];
extern void espSys_effDataRegist(void *sys, int no, void *data);
extern int cModel_setupFromPack(void *self);
extern void cModel_calcParts(void *m);
extern void IK_InverseKinematics(void *a, void *b);
extern void cModel_calcWorldParts(void *m);
extern void cParts_setRotationOrder(void *m, int order);
extern void cObjBase_KageInit(void *a, void *b, void *c);

#define EM_SETUP_COPY   0x1510      /* the room entry is kept here */
#define EM_SETUP_EFF    0xD7
#define EM_HALF         0.5f

/* Sets up the enemy from its room entry: keeps a copy of the entry, registers
 * its effect data, and refuses (returning 0) when its clear flag for the
 * current mode is already set. Otherwise loads the model, runs the first
 * motion frame, sets the shadow and the start effect and returns 1. */
__attribute__((section(".text.cEma6_setupFromRoomEntry")))
int cEma6_setupFromRoomEntry(char *self, SET_EM_DATA *data, int arg)
{
    SET_EM_DATA *copy;
    char *m;
    long t;

    copy = (SET_EM_DATA *)(self + EM_SETUP_COPY);
    copy->objId = data->objId;
    cVec_copy3(&copy->pos, &data->pos);
    copy->rot = data->rot;
    copy->flags = data->flags;
    copy->seBank = data->seBank;
    copy->seNo = data->seNo;
    copy->appPattern = data->appPattern;
    copy->entryNo = data->entryNo;
    m = *(char **)(self + 0x304);
    *(int *)(self + 0x564) = data->seBank;
    espSys_effDataRegist(D_007419A0, EM_SETUP_EFF, (void *)(*(int *)(m + 0x10) + (int)m));
    switch (D_00747A50) {
    case 0x105:
        if (((ClearRecW *)D_00569B70)->word14 & 0x4000)
            return 0;
        break;
    case 0x102:
        if (((ClearRecW *)D_00569B70)->word14 & 0x2000)
            return 0;
        break;
    case 0x204:
        if (((ClearRecW *)D_00569B70)->word14 & 0x1000)
            return 0;
        break;
    case 0x300:
        if (((ClearRecW *)D_00569B70)->word14 & 0x800)
            return 0;
        break;
    case 0x404:
        if (((ClearRecW *)D_00569B70)->word14 & 0x400)
            return 0;
        break;
    case 0x503:
        if (((ClearRecW *)D_00569B70)->word14 & 0x200)
            return 0;
        break;
    case 0x607: {
        unsigned long byte = D_00569B70->clear15;
        long set = byte & 1;

        if (set == 0)
            break;
        return 0;
    }
    case 0x701:
        if (((unsigned long)((ClearRecW *)D_00569B70)->word14 >> 7) & 1)
            return 0;
        break;
    case 0x802: {
        unsigned long word = ((ClearRecW *)D_00569B70)->word14;
        unsigned long bit = word >> 6;
        long set = bit & 1;

        if (set == 0)
            break;
        return 0;
    }
    default:
        break;
    }
    if (cModel_setupFromPack(self) == 0)
        return 0;
    func_0028EBF0(self, data, arg);
    m = *(char **)(self + 0x304);
    *(float *)(self + 0x110) = *(float *)(self + 0x114) = *(float *)(self + 0x118) = EM_HALF;
    func_002A8578(self, (void *)(*(int *)(m + 0xC) + (int)m), 0, 0, 0.0f, 0, 0);
    moveMotion(self);
    cModel_calcParts(self);
    IK_InverseKinematics(self + 0x448, self);
    cModel_calcWorldParts(self);
    *(unsigned int *)(self + 0x258) |= 0x80000000;
    cParts_setRotationOrder(self, 4);
    *(char *)(self + 0x531) = 0;
    cObjBase_KageInit(self, self + 0x670, D_003C3F68);
    SetEffect(EM_SETUP_EFF, 1, self, 0, -1, -1);
    *(int *)(self + 0x1550) = 0;
    return 1;
}
