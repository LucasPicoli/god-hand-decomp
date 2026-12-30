/* sn-2.95.3-136 matched TU. */
/* 0x37F4F8, file browser: read the picked .acx into memory and play its first entry. */
#include "godhand/menuCtl.h"
#include "godhand/heapArena.h"
#include "godhand/sceFs.h"
#include "godhand/adxPly.h"

extern const char D_0045C208[];                 /* "" */
#define STDSTRING_EMPTY D_0045C208
#include "godhand/StdStringInl.h"
#include "godhand/newlibStdio.h"

extern void func_00385A20(void *);
extern void func_0032A6D0(int, int, int);        /* ADXT_SetOutPan */
extern void func_0032BDC0(int, void *, int);
extern unsigned short D_003F2060[];              /* output volume by index, 127 the loudest */

__attribute__((section(".text.func_0037F4F8")))
void func_0037F4F8(MenuCtl *self)
{
    FileEntry *picked;
    FileEntry entry;
    /* a FileEntry for its string: C keeps a one-word StdString in a register, and retail's is
     * on the stack */
    FileEntry dir;
    char *path;
    /* the assignment's two pointers: retail keeps the target in $s0 and the reference it
     * returns in $s2 (0x37F59C, 0x37F5A0), and reads the length through self */
    StdString *dst;
    StdString *name;
    const char *text;
    size_t len;
    MenuList *list;
    MenuInfo *info;
    int fd;
    int size;
    int r;

    picked = &self->browser->entries.start[self->pick];
    entry.name.dat = StdStringRep_grab(STDSTRING_REP(&picked->name));
    entry.isDir = picked->isDir;
    list = &self->list;
    info = &list->info;
    path = StdStringRep_grab(STDSTRING_REP(&self->browser->path));
    dst = &self->acxName;
    dir.name.dat = path;
    name = dst;
    if (&dir.name != name) {
        StdStringRep_release(STDSTRING_REP(&self->acxName));
        dst->dat = StdStringRep_grab(STDSTRING_REP(&dir.name));
    }
    StdStringRep_release(STDSTRING_REP(&dir.name));
    text = StdString_cStr(&entry.name);
    len = strlen(text);
    func_003BB178(name, STDSTRING_REP(&self->acxName)->len, 0, text, len);
    func_00385A20(self);

    StdString_initText(&dir.name, D_0045C250);
    StdString_append(&dir.name, StdString_cStr(&self->acxName));
    fd = sceOpen(StdString_cStr(&dir.name), 1);
    if (fd < 0) {
        func_003A6A20(D_0045C258, StdString_cStr(&dir.name));
        list->result = 3;
        self->state = 11;
        StdStringRep_release(STDSTRING_REP(&dir.name));
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    list->dir = func_0031C890(size);
    if (list->dir == 0) {
        sceClose(fd);
        func_003A6A20(D_0045C220);
        list->result = 1;
        self->state = 11;
        StdStringRep_release(STDSTRING_REP(&dir.name));
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }
    sceRead(fd, list->dir, size);
    sceClose(fd);
    r = func_00380AE8(self, info, list);
    if (r != 0) {
        list->result = r;
        self->state = 11;
        StdStringRep_release(STDSTRING_REP(&dir.name));
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }
    list->unk06 = 127;
    list->unk04 = D_003F2060[list->unk06];
    ADXT_SetOutVol((AdxPly *)info->handle, list->unk04); /* (AdxPly *): handle holds it as an int */
    list->unk08 = -128;
    list->unk0A = -128;
    func_0032A6D0(info->handle, 0, list->unk08);
    func_0032A6D0(info->handle, 1, list->unk0A);
    info->unk20 = func_0032A988(info->handle);
    self->cursor = 0;
    func_0032BDC0(info->handle, list->dir, 0);
    self->state = 7;
    StdStringRep_release(STDSTRING_REP(&dir.name));
    StdStringRep_release(STDSTRING_REP(&entry.name));
}
