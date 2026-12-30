/* sn-2.95.3-136 matched TU. */
#include "godhand/stepObj.h"

extern void func_002B3078(void *a0);
extern void func_002B3EC8(void *a0);
extern void ScriptRun_choiceWrap(void *a0);
extern void PhaseJob_step(void *a0);
extern void func_002B4390(void *a0);

__attribute__((section(".text.func_002B2438")))
void func_002B2438(char *a0)
{
    unsigned char idx = *(unsigned char *)(a0 + 0xC);
    unsigned short v0;

    switch (idx) {
    case 0:
        if (UpdatePlayStage(a0) == 0) {
            break;
        }
    case 1:
        func_002B3078(a0);
        break;
    case 2:
        /* (cMessageWin *): a0 is a char * here, for its raw offsets */
        StepObj_stepTimer((cMessageWin *)a0);
        break;
    case 3:
        /* (cMessageWin *): a0 is a char * here, for its raw offsets */
        func_002B3D70((cMessageWin *)a0);
        break;
    case 4:
        func_002B3EC8(a0);
        break;
    case 5:
        ScriptRun_choiceWrap(a0);
        break;
    case 6:
        PhaseJob_step(a0);
    case 7:
        break;
    }
    v0 = *(unsigned short *)(a0 + 0x2E);
    if (v0 != 0) {
        *(unsigned short *)(a0 + 0x2E) = v0 - 1;
    }
    func_002B4390(a0);
}
