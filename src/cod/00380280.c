/* sn-2.95.3-136 matched TU. */
/* 0x380280, 952 bytes, file browser: draw the folder's page of entries and the picked files. */
#include "godhand/menuCtl.h"

extern const char D_0045C208[];                 /* "" */
#define STDSTRING_EMPTY D_0045C208
#include "godhand/StdStringInl.h"

extern void func_002E0DE8(int, int, int, const char *, ...);

__attribute__((section(".text.func_00380280")))
void func_00380280(MenuCtl *self)
{
    /* a FileEntry for its string: C keeps a one-word StdString in a register, and retail's is
     * on the stack */
    FileEntry dir;
    FileEntry *row;
    FileEntry entry;
    unsigned int i;
    unsigned int end;
    int y;
    const char *fmt;

    func_002E0DE8(0x11, 3, 0xD, D_0045C368);
    fmt = D_0045C380;
    dir.name.dat = StdStringRep_grab(STDSTRING_REP(&self->browser->path));
    func_002E0DE8(3, 5, 8, fmt, StdString_cStr(&dir.name));
    StdStringRep_release(STDSTRING_REP(&dir.name));
    end = self->top + MENUBROWSE_PAGE;
    if (self->browser->entries.finish - self->browser->entries.start < end)
        end = self->browser->entries.finish - self->browser->entries.start;
    y = 7;
    for (i = self->top; i < end; i++) {
        row = &self->browser->entries.start[i];
        entry.name.dat = StdStringRep_grab(STDSTRING_REP(&row->name));
        entry.isDir = row->isDir;

        /* short: retail sign-extends the row in each call */
        if (entry.isDir)
            func_002E0DE8(5, (short)y, 0xC, D_0045C390);
        else
            func_002E0DE8(5, (short)y, 0xD, D_0045C398);
        /* short, as above */
        func_002E0DE8(0xA, (short)y, 8, D_0045C1C8, StdString_cStr(&entry.name));
        y++;
        StdStringRep_release(STDSTRING_REP(&entry.name));
    }
    func_002E0DE8(3, 0x17, 8, D_0045C3A0, self->slotNo,
                  StdString_cStr(&self->name[self->slotNo]));
    func_002E0DE8(3, 0x18, 8, D_0045C3B0, StdString_cStr(&self->aixName));
    func_002E0DE8(3, 0x19, 8, D_0045C3C0, StdString_cStr(&self->afsName));
    func_002E0DE8(3, 0x1A, 8, D_0045C3D0, StdString_cStr(&self->acxName));
}
