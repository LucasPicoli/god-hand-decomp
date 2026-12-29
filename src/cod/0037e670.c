/* sn-2.95.3-136 matched TU. */
/* 0x37E670, 616 bytes, file browser: the decide button on the picked entry. */
#include "godhand/menuCtl.h"

extern const char D_0045C208[];                 /* "" */
#define STDSTRING_EMPTY D_0045C208
#include "godhand/StdStringInl.h"

extern void func_0037EDA8(void *);              /* open the picked .aix */

__attribute__((section(".text.func_0037E670")))
void func_0037E670(MenuCtl *self)
{
    FileEntry *picked;
    FileEntry entry;

    if (StdString_pathDepth(&self->browser->path) != 0 && self->pick == 0) {
        func_003863B8(self->browser);
        if (func_0037E8D8(self))
            self->state = 12;
        return;
    }

    picked = &self->browser->entries.start[self->pick];
    entry.name.dat = StdStringRep_grab(STDSTRING_REP(&picked->name));
    entry.isDir = picked->isDir;

    if (entry.isDir) {
        func_00386520(self->browser, StdString_cStr(&entry.name));
        if (func_0037E8D8(self))
            self->state = 12;
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }
    if (func_003866B8(self->browser, StdString_cStr(&entry.name), D_0045C118)) {
        func_0037EDA8(self);
    } else if (func_003866B8(self->browser, StdString_cStr(&entry.name), D_0045C110)) {
        func_0037E908(self);
    } else if (func_003866B8(self->browser, StdString_cStr(&entry.name), D_0045C120)) {
        func_0037F0E0(self);
    } else {
        func_0037F4F8(self);
    }
    StdStringRep_release(STDSTRING_REP(&entry.name));
}
