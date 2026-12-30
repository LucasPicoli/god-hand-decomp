#include "godhand/cTaskManager.h"

extern void func_002D5788(void *, int);

__attribute__((section(".text.func_002D51C0")))
void func_002D51C0(cTaskManager *parent, int index, int value)
{
    func_002D5788(parent->works + index * TASKMGR_WORK_SIZE, value);
}
