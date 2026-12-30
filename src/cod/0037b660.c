/* sn-2.95.3-136: func_0037B660, one step of the effect page: trg bit 4 only moves to the other
 * row's first column; otherwise runs the handler of a pressed button, or the normal update. */
#include "godhand/menuCtl.h"

extern void func_0037B720(MenuActObj *a);
extern void func_0037B768(MenuActObj *a);
extern int IsActorActiveOrReady_379EC0(MenuActObj *a);
extern void func_0037A1F0(MenuActObj *a);
extern int func_0037A4C8(MenuActObj *a);
extern int func_0037B798(MenuActObj *a);
extern int func_0037B808(MenuActObj *a);
extern void func_0037A298(MenuActObj *a);

__attribute__((section(".text.func_0037B660")))
void func_0037B660(MenuActObj *a)
{
    int press;

    if (a->trg & 4) {
        a->col = 0;
        a->row ^= 1;
        return;
    }
    press = a->press;
    if (press & 0x10) {
        func_0037B720(a);
        return;
    }
    if (press & 0x80) {
        func_0037B768(a);
        return;
    }
    if (IsActorActiveOrReady_379EC0(a) != 0)
        return;
    func_0037A1F0(a);
    if (func_0037A4C8(a) == 0 && func_0037B798(a) == 0)
        func_0037B808(a);
    func_0037A298(a);
}
