/* sn-2.95.3-136 matched TU. */
#include "godhand/cScenario.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/DispMgr.h"
#include "godhand/newlibString.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cSubScr.h"
#include "godhand/ptrVec.h"
#include "godhand/cEmSetParam.h"

extern void Trans_Clipmatrix_set(void);
extern void func_002C3818(int);
extern void func_002AF028(int);
extern void TransEsp(void);
extern void func_00160B90(int);
extern void func_002BECB0(void *, long);
extern unsigned char D_0071B940[];
extern unsigned char D_00741940[];
extern unsigned char D_00741960[];
extern unsigned char D_00741980[];

__attribute__((section(".text.func_00302930")))
void func_00302930(void *a0, int a1, int a2) {
    a1 = a1 & 0xFFFF;
    if (*(unsigned short*)((char*)a0 + 0x224) == 0) {
        *(unsigned short*)((char*)a0 + 0x224) = a1;
        return;
    }
    {
        int iv = (int)(*(float*)((char*)a0 + 0x228));
        unsigned short cur = *(unsigned short*)((char*)a0 + 0x224);
        int diff = (int)cur - (iv & 0xFFFF);
        if (a2 == 1 || (a2 == 0 && diff < a1)) {
            *(unsigned short*)((char*)a0 + 0x224) = a1 + iv;
        }
    }
}

__attribute__((section(".text.Trans")))
void Trans(void) {
    Trans_Clipmatrix_set();
    cScrSpriteDraw_drawInit(D_003C2FB0);
    ObjTrans();
    func_002C3818(D_003C2F84);
    func_002AF028((int)D_003C23A4); /* (int): func_002AF028 takes it as an int */
    TransEsp();
    func_001410A8(Cockpit);
    func_00160B90((int)D_003BD930); /* (int): func_00160B90 takes it as an int */
}

__attribute__((section(".text.cScenario_setOmBreak")))
/* Put the object with this name on the break list. */
void cScenario_setOmBreak(cScenario *self, const char *name) {
    cRoomSave *p = &D_005E8658;
    long acc = 0;
    int i = 0;
    if (*name != 0) {
        do {
            long c = *name;
            acc |= c << (i * 8);
            i++;
            name++;
        } while (i < 8 && *name != 0);
    }
    func_002BECB0(p, acc);
}

__attribute__((section(".text.InitEmitterWork")))
void InitEmitterWork(void) {
    func_003A52F0(D_0071B940, 0, 0x26000);
    func_003A52F0(D_00741940, 0, 0x20);
    func_003A52F0(D_00741960, 0, 0x20);
    func_003A52F0(D_00741980, 0, 0x20);
}
