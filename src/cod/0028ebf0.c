/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cIDBase.h"
#include "godhand/DispMgr.h"

extern void cIDBase_restartAnim(cIDBaseObj *self);

/* This unit's view of the entered enemy's 0x5AC to 0x664 fields (no class name in retail). */
typedef struct EmInitView {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x610 - 0x5AC];
    int unk610;                         /* 0x610 */
    unsigned char unk614;               /* 0x614 */
    unsigned char unk615;               /* 0x615 */
    unsigned char active;               /* 0x616 */
    unsigned char unk617;               /* 0x617 */
    char unk618[0x622 - 0x618];
    unsigned char unk622;               /* 0x622 */
    unsigned char forceShown;           /* 0x623 */
    char unk624[4];
    void *entryParent;                  /* 0x628 the parent it was entered with */
    unsigned short unk62C;              /* 0x62C */
    char pad62E[2];
    float unk630;                       /* 0x630 */
    char unk634[0x644 - 0x634];
    float unk644;                       /* 0x644 */
    char unk648[0x660 - 0x648];
    cIDBaseObj *anim;                   /* 0x660 */
} EmInitView;

/* Put a newly entered enemy at data's position (also its home position posA)
 * and heading, keep parent at 0x628, set unk531 to 3, clear its state fields,
 * set the floats at 0x630, 0x644 and 0x3A8 to 1.0, restart its HUD bar
 * animation (the record picked by actor id 0x2A0 to 0x2FF), set texFlags bit
 * 0x08000000 and give it the default effect handle (effNo -1, effArg 2).
 * Returns 1. */
__attribute__((section(".text.func_0028EBF0")))
int func_0028EBF0(cGameObj *self, SET_EM_DATA *data, void *parent)
{
    EmInitView *em = (EmInitView *)self;

    cVec_copy3(em->pos, &data->pos);
    cVec_copy3(&em->posA, em->pos);
    em->rot.y = data->rot;
    em->entryParent = parent;
    em->unk531 = 3;
    em->unk610 = 0;
    em->unk614 = 0;
    em->unk615 = 0;
    em->active = 0;
    em->forceShown = 0;
    em->unk62C = 0;
    em->unk617 = 0;
    em->unk622 = 0;
    em->unk630 = 1.0f;
    em->unk644 = 1.0f;
    if (cGameObj_idInRange(self, 0x2A0, 0x300) & 0xFF) {
        em->anim = (cIDBaseObj *)&Cockpit->unk06E0[0xE50 - 0x6E0];
    } else {
        em->anim = (cIDBaseObj *)&Cockpit->unk06E0[0xE00 - 0x6E0];
    }
    cIDBase_restartAnim(em->anim);
    em->texFlags |= 0x08000000;
    em->effNo = -1;
    em->effArg = 2;
    *(float *)&em->unk3A0[8] = 1.0f;
    return 1;
}
