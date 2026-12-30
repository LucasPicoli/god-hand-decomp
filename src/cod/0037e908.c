/* sn-2.95.3-136 matched TU. */
/* 0x37E908, file browser: open the picked .adx in the current slot and start it. */
#include "godhand/menuCtl.h"
#include "godhand/adxPly.h"

extern const char D_0045C208[];                 /* "" */
#define STDSTRING_EMPTY D_0045C208
#include "godhand/StdStringInl.h"

extern void func_0032A6D0(int, int, int);        /* ADXT_SetOutPan */
extern void ADXT_StartFname(int, const char *);
extern unsigned short D_003F2060[];              /* output volume by index, 127 the loudest */

__attribute__((section(".text.func_0037E908")))
void func_0037E908(MenuCtl *self)
{
    MenuSlot *slot = &self->slot[self->slotNo];
    MenuInfo *info = &slot->info;
    FileEntry *picked;
    FileEntry entry;
    /* a FileEntry for its string: C keeps a one-word StdString in a register, and retail's is
     * on the stack */
    FileEntry dir;
    size_t slotNo;
    int r;

    picked = &self->browser->entries.start[self->pick];
    entry.name.dat = StdStringRep_grab(STDSTRING_REP(&picked->name));
    entry.isDir = picked->isDir;
    slotNo = self->slotNo;
    dir.name.dat = StdStringRep_grab(STDSTRING_REP(&self->browser->path));
    StdString_assign(&self->name[slotNo], &dir.name);
    StdStringRep_release(STDSTRING_REP(&dir.name));
    StdString_append(&self->name[self->slotNo], StdString_cStr(&entry.name));
    r = func_00380AE8(self, info, slot);
    if (r != 0) {
        slot->result = r;
        self->state = 8;
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }
    slot->unk06 = 127;
    slot->unk04 = D_003F2060[slot->unk06];
    ADXT_SetOutVol((AdxPly *)info->handle, slot->unk04); /* (AdxPly *): handle holds it as an int */
    slot->unk08 = -128;
    slot->unk0A = -128;
    func_0032A6D0(info->handle, 0, slot->unk08);
    func_0032A6D0(info->handle, 1, slot->unk0A);
    info->unk20 = func_0032A988(info->handle);

    StdString_initText(&dir.name, D_0045C210);
    StdString_append(&dir.name, StdString_cStr(&self->name[self->slotNo]));
    ADXT_StartFname(info->handle, StdString_cStr(&dir.name));
    self->state = 2;
    StdStringRep_release(STDSTRING_REP(&dir.name));
    StdStringRep_release(STDSTRING_REP(&entry.name));
}
