#include "godhand/adxPly.h"
#include "godhand/menuCtl.h"

extern int func_0032DCD0(void *ply, int a1);
extern int func_0032E118(void *ply);
extern int func_0032A530(int handle);
extern int func_0032E1F0(void *ply);
extern int func_0032E280(void *ply);
extern int func_0032E310(void *ply);
extern int func_0032A4A8(int handle);
extern int func_0032A648(int handle);
extern void func_00381D60(MenuCtl *self, MenuSndInfo *info, MenuPage *page);

__attribute__((section(".text.func_0037FE78")))
int func_0037FE78(MenuCtl *self, MenuPage *page)
{
    if (page->flags & 2) {
        MenuSndInfo *a = &page->aix2;
        int h = func_0032DCD0(a->ply, 0);
        if (GuardedCall_00329FD0_329F98((AdxPly *)h) != 2)
            return 0;
        a->total = func_0032E118(a->ply);
        a->rate = func_0032A530(h);
        a->track = func_0032E1F0(a->ply);
        a->phrase = func_0032E280(a->ply);
        a->song = func_0032E310(a->ply);
        func_00381D60(self, a, page);
        return 1;
    } else {
        MenuInfo *m = &page->info2;
        if (GuardedCall_00329FD0_329F98((AdxPly *)m->handle) < 2)
            return 0;
        m->f00 = func_0032A4A8(m->handle);
        m->f04 = func_0032A530(m->handle);
        m->f08 = func_0032A5B8((AdxPly *)m->handle);
        m->f0C = func_0032A648(m->handle);
        func_00380EB0(self, m, (MenuList *)page);
        return 1;
    }
}
