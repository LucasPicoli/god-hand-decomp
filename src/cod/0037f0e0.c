/* sn-2.95.3-136 matched TU. */
/* 0x37F0E0, 1048 bytes, file browser: start reading the picked .afs's table. */
#include "godhand/menuCtl.h"
#include "godhand/heapArena.h"

extern const char D_0045C208[];                 /* "" */
#define STDSTRING_EMPTY D_0045C208
#include "godhand/StdStringInl.h"
#include "godhand/newlibStdio.h"

extern void UpdateChildAndFreeSoundHandle(void *);
extern int func_003229D0(int, const char *, int, void *);

__attribute__((section(".text.func_0037F0E0")))
void func_0037F0E0(MenuCtl *self)
{
    FileEntry *picked;
    FileEntry entry;
    /* a FileEntry for its string: C keeps a one-word StdString in a register, and retail's is
     * on the stack */
    FileEntry dir;
    char *path;
    /* the assignment's two pointers: retail keeps the target in $s0 and the reference it
     * returns in $s3 (0x37F17C, 0x37F180), and reads the length through self */
    StdString *dst;
    StdString *name;
    const char *text;
    size_t len;
    MenuPage *page;

    picked = &self->browser->entries.start[self->pick];
    entry.name.dat = StdStringRep_grab(STDSTRING_REP(&picked->name));
    entry.isDir = picked->isDir;
    page = &self->page;
    path = StdStringRep_grab(STDSTRING_REP(&self->browser->path));
    dst = &self->afsName;
    dir.name.dat = path;
    name = dst;
    if (&dir.name != name) {
        StdStringRep_release(STDSTRING_REP(&self->afsName));
        dst->dat = StdStringRep_grab(STDSTRING_REP(&dir.name));
    }
    StdStringRep_release(STDSTRING_REP(&dir.name));
    text = StdString_cStr(&entry.name);
    len = strlen(text);
    func_003BB178(name, STDSTRING_REP(&self->afsName)->len, 0, text, len);
    UpdateChildAndFreeSoundHandle(self);
    page->list = func_0031C890(0x31C);
    if (page->list == 0) {
        func_003A6A20(D_0045C220);
        page->result = 1;
        self->state = 10;
        StdStringRep_release(STDSTRING_REP(&entry.name));
        return;
    }

    StdString_initText(&dir.name, D_0045C210);
    StdString_append(&dir.name, StdString_cStr(&self->afsName));
    func_003229D0(0xFF, StdString_cStr(&dir.name), 0, page->list);
    self->state = 4;
    self->unk06 = 0;
    StdStringRep_release(STDSTRING_REP(&dir.name));
    StdStringRep_release(STDSTRING_REP(&entry.name));
}
