/* sn-2.95.3-136 matched TU. */
#include "godhand/drawQueue.h"

__attribute__((section(".text.func_0031A650")))
void func_0031A650(void *queue, int kind, int prio, void *start, void *end)
{
    int half;

    if (kind >= 10) {
        return;
    }
    half = D_007476B0;
    if (end == (void *)0) {
        end = start;
    }
    func_0014FF00(((DrawQueue *)queue)->list[kind][half & 1], prio, start, end);
}
