#include "godhand/seqNode.h"

__attribute__((section(".text.vregFadeControl")))
void vregFadeControl(SeqNode *n)
{
    unsigned short f = n->flags;
    if ((f & 0x40) == 0)
        return;
    if (n->fade.cur == n->fade.target) {
        n->flags = f | 0x20;
        func_0037D820(n);
        return;
    }
    func_00378070(&n->fade);
    n->sub |= 0x9;
}
