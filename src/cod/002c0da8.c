/* sn-2.95.3-136 matched TU. */

#include "godhand/SndSeParam.h"
#include "godhand/cSceAtUnit.h"
#include "godhand/cArea.h"
#include "godhand/menuCtl.h"

extern void func_002E0DE8(int, int, int, const char *, ...);
extern void func_00379838(char *);
extern char D_0045B350[], D_0045B360[], D_0045B370[], D_0045B388[], D_0045B3A0[];
extern char D_0045B3B8[], D_0045B3D0[], D_0045B3E8[], D_0045B400[], D_0045B418[];
extern char D_0045B430[], D_0045B448[], D_0045B460[], D_0045B478[], D_0045B490[];
extern char D_0045B4A8[], D_0045B4C0[], D_0045B4D8[], D_0045B4F0[], D_0045B508[];
extern char D_0045B520[], D_0045B538[], D_0045B550[], D_0045B560[], D_0045B578[];
extern char D_0045B590[], D_0045B5A8[];
extern void func_001F88A8(cArea *o, float *s, float x, float y, float z, unsigned char t);

/* sn-2.95.3-136, cloned from func_003794D0. */





extern SndSeBank *D_00773250[];         /* sound banks by index */
extern short D_003F2060[];              /* volume curve, 0..0x7F */
extern char *D_003F2600[];              /* SRD_TYPE names */







#define SNDSE_PAGE_X    0x1B            /* debug page column */
#define SNDSE_COLOR     8
#define SNDSE_COLOR_BAD 0xD

/* Print the debug page of the sound effect parameters at owner + 0x9C, one
 * line per field, then the two pages after it. */
__attribute__((section(".text.SndSeParam_drawDebugPage")))
void SndSeParam_drawDebugPage(char *owner)
{
    SndSeParam *p = (SndSeParam *)(owner + 0x9C);
    int x = SNDSE_PAGE_X;
    signed char tbl;
    SndSeBank *bank;
    SndSeBankEnt *ent;
    int ste;
    int srd;

    if (p->flags & SNDSE_FLAG_DUMMY) {
        func_002E0DE8(SNDSE_PAGE_X, 3, SNDSE_COLOR_BAD, D_0045B350);
        func_002E0DE8(SNDSE_PAGE_X, 4, SNDSE_COLOR_BAD, D_0045B360);
        func_002E0DE8(SNDSE_PAGE_X, 5, SNDSE_COLOR_BAD, D_0045B350);
        return;
    }
    func_002E0DE8(SNDSE_PAGE_X, 3, SNDSE_COLOR, D_0045B370, p->smpNo);
    tbl = p->tblIdx;
    if (tbl == SNDSE_TBL_FIX) {
        func_002E0DE8(SNDSE_PAGE_X, 4, SNDSE_COLOR, D_0045B388);
    } else {
        func_002E0DE8(SNDSE_PAGE_X, 4, SNDSE_COLOR, D_0045B3A0, tbl);
    }
    if (p->bankEnt != SNDSE_NO_BANK_ENT) {
        bank = D_00773250[p->bank];
        if (bank == 0)
            return;
        ent = &bank->ent[p->bankEnt];
        ste = ent->steScale * p->steVol / SNDSE_VOL_MAX;
        srd = ent->srdScale * p->srdVol / SNDSE_VOL_MAX;
        func_002E0DE8((short)x, 6, SNDSE_COLOR, D_0045B3B8, p->steVol, D_003F2060[ste]);
        func_002E0DE8((short)x, 7, SNDSE_COLOR, D_0045B3D0, p->srdVol, D_003F2060[srd]);
    } else {
        func_002E0DE8((short)x, 6, SNDSE_COLOR, D_0045B3E8, p->steVol);
        func_002E0DE8((short)x, 7, SNDSE_COLOR, D_0045B400, p->srdVol);
    }
    func_002E0DE8((short)x, 8, SNDSE_COLOR, D_0045B418, p->stePan);
    if (p->flags & SNDSE_FLAG_PAN_FIX) {
        func_002E0DE8((short)x, 9, SNDSE_COLOR, D_0045B430);
    } else {
        func_002E0DE8((short)x, 9, SNDSE_COLOR, D_0045B448);
    }
    if (p->efx & SNDSE_EFX_ON) {
        func_002E0DE8((unsigned int)(x << 16) >> 16, 0xA, SNDSE_COLOR, D_0045B460);
    } else {
        func_002E0DE8((unsigned int)(x << 16) >> 16, 0xA, SNDSE_COLOR, D_0045B478);
    }
    func_002E0DE8((short)x, 0xC, SNDSE_COLOR, D_0045B490, p->rndPchL);
    func_002E0DE8((short)x, 0xD, SNDSE_COLOR, D_0045B4A8, p->rndPchH);
    func_002E0DE8((short)x, 0xF, SNDSE_COLOR, D_0045B4C0, p->chNo);
    func_002E0DE8((short)x, 0x10, SNDSE_COLOR, D_0045B4D8, p->poly);
    func_002E0DE8((short)x, 0x11, SNDSE_COLOR, D_0045B4F0, p->prioNo);
    if (p->flags & SNDSE_FLAG_PRIO_F) {
        func_002E0DE8((short)x, 0x12, SNDSE_COLOR, D_0045B508);
    } else {
        func_002E0DE8((short)x, 0x12, SNDSE_COLOR, D_0045B520);
    }
    func_002E0DE8((short)x, 0x14, SNDSE_COLOR, D_0045B538, p->srdDir);
    func_002E0DE8((short)x, 0x15, SNDSE_COLOR, D_0045B550, D_003F2600[p->srdType]);
    func_002E0DE8((short)x, 0x17, SNDSE_COLOR, D_0045B560, p->free[0]);
    func_002E0DE8((short)x, 0x18, SNDSE_COLOR, D_0045B578, p->free[1]);
    func_002E0DE8((short)x, 0x19, SNDSE_COLOR, D_0045B590, p->free[2]);
    func_002E0DE8((short)x, 0x1A, SNDSE_COLOR, D_0045B5A8, p->free[3]);
    func_00379838(owner);
    func_00379910((MenuActObj *)owner);
}

/* sn-2.95.3-136. */



/* The area setter (0x1F88A8) with the shape byte declared last. Under the EABI
 * the byte still travels in $a2 and the three floats in $f12..$f14, so the
 * call is the same; declared this way the argument setup runs in retail's
 * order (the andi lands in the jal slot). Its definition lists t third. */


/* Set the unit's area: centre pos, shape kind, width and depth both sx, height sz. */
__attribute__((section(".text.cSceAtUnit_AreaSet")))
void cSceAtUnit_AreaSet(cSceAtUnit *self, float *pos, int kind, float sx, float sz)
{
    func_001F88A8((cArea *)self->area, pos, sx, sx, sz, kind);
}
