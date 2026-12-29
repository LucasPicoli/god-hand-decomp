#include "godhand/menuCtl.h"
#include "godhand/globals.h"

extern void ADXF_Close(int req);
extern int strncasecmp(const char *a, const char *b, unsigned int n);
extern void func_0031C900(void *buf);
extern int func_00381B38(MenuCtl *self, MenuSndInfo *info, MenuPage *page);
extern void func_0032DA28(void *ply, int a1, int cursor);
extern void func_0032BB48(int handle, int a1, int cursor);

__attribute__((section(".text.func_0037FD28")))
int func_0037FD28(MenuCtl *self, MenuPage *page)
{
    int *b = (int *)page->buf;
    int r;
    MenuInfo *m;

    if (b[0] == 0 && b[1] == 0 && b[2] == 0 && b[3] == 0)
        return 1;
    ADXF_Close(page->req);
    if (strncasecmp((char *)page->buf, D_0045C2A8, 4) == 0)
        page->flags |= 2;
    else
        page->flags &= ~2;
    func_0031C900(page->buf);
    if (page->flags & 2) {
        MenuSndInfo *a = &page->aix2;
        r = func_00381B38(self, a, page);
        if (r == 0) {
            func_0032DA28(a->ply, 0xFF, self->unk06);
            return 0;
        }
    } else {
        m = &page->info2;
        r = func_00380AE8(self, m, page);
        if (r == 0)
            goto fail;
    }
    page->result = r;
    return 1;
fail:
    func_0032BB48(m->handle, 0xFF, self->unk06);
    return 0;
}
