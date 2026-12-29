/* sn-2.95.3-136 */
#include "godhand/menuCtl.h"
#include "godhand/globals.h"

extern int func_00323000(int ptid);
extern void ADXF_Close(int adxf);
extern int func_00323E80(int a0, int a1, int a2);
extern void *func_0031C8B8(unsigned int size, unsigned int align);
extern void func_003A6A20(const char *s);

/* Once the partition has loaded, opens the selected file and starts reading
 * its first sector into a new buffer; reports and closes it when the buffer
 * can't be allocated. */
__attribute__((section(".text.func_0037FC28")))
void func_0037FC28(MenuCtl *self)
{
    MenuPage *page = &self->page;

    if (func_00323000(0xFF) != 3) {
        return;
    }
    page->req = func_00323918(0xFF, self->unk06);
    page->buf = func_0031C8B8(0x800, 0x40);
    if (page->buf == 0) {
        func_003A6A20(D_0045C270);
        page->result = 1;
        ADXF_Close(page->req);
        self->state = 10;
    } else {
        func_00323E80(page->req, 1, (int)page->buf);
        self->state = 5;
    }
}
