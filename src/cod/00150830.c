/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cSubScrShopMain.h"
#include "godhand/heapArena.h"
#include "godhand/mtx.h"
#include "godhand/newlibStdio.h"
#include "godhand/newlibStdlib.h"
#include "godhand/roomStart.h"

extern void cDoor_aimJump();
extern void func_001FFF30();
extern void cRelSys_loadSlot(void *, int);
extern void _sceSifLoadModule(int, int, int, void *, int);

__attribute__((section(".text.cScenario_beginRoomJump_2C4548")))
void cScenario_beginRoomJump_2C4548(int a0, unsigned short a1, int a2, unsigned char a3,
                                  int a4, unsigned char a5)
{
    cDoor_aimJump(D_00583EC0, a1, a2, a3, a4, a5);
}

__attribute__((section(".text.cScenario_beginRoomJumpForce")))
void cScenario_beginRoomJumpForce(int a0, unsigned short a1, int a2, unsigned char a3,
                                  int a4, unsigned char a5)
{
    func_001FFF30(D_00583EC0, a1, a2, a3, a4, a5);
}

__attribute__((section(".text.func_0016BC78")))
void func_0016BC78(cSubScrShopMain *self)
{
    func_0016B1F8(self, cRecordIndex_getLimit(&D_005FEC58));
}

__attribute__((section(".text.func_002ACCD8")))
int func_002ACCD8(void *a0) { return func_003A52F0(a0, 0, 0x100); }

__attribute__((section(".text.func_002BE838")))
void func_002BE838(void *a0, int a1, int a2) { cRelSys_loadSlot((char *)a0 + a2 * 8, a1); }

__attribute__((section(".text.func_002D3220")))
int func_002D3220(void *a0) { return func_003A52F0(a0, 0, 0xC0); }

__attribute__((section(".text.func_0031C8B8")))
void *func_0031C8B8(unsigned int size, unsigned int align)
{
    return _MemoryAlloc(size, align, D_003C3CF0);
}

__attribute__((section(".text.func_003A9470")))
char *func_003A9470(char *s, const char *delim)
{
    /* strtok */
    return func_003A9498(s, delim, &_REENT->_new._reent._strtok_last);
}

__attribute__((section(".text.sceSifLoadModule")))
void sceSifLoadModule(int a0, int a1, int a2)
{
    char buf[0x10];
    _sceSifLoadModule(a0, a1, a2, buf, 0);
}

__attribute__((section(".text.VecRotVec")))
void VecRotVec(int a0, int a1, int a2, int a3)
{
    float buf[16];
    /* (const cVec *): this wrapper still takes its rotation as an int. */
    MtxInitRotVec(buf, (const cVec *)a2, a3 & 0xFF);
    Tramp_func_0030A2B0_001508D8((cVec *)a0, buf, (const cVec *)a1);
}
