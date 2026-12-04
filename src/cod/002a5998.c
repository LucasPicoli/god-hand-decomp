/* sn-2.95.3-136 matched TU. */
#include "godhand/cGame.h"

extern unsigned int D_00747A24;
extern int D_00752C00[];
extern void cTaskWork_sleep(int a0, int a1);
extern void cTaskWork_exit(int a0);

__attribute__((section(".text.func_002A5998")))
void func_002A5998(void) {
    D_00747A24 = D_00747A24 | 0x80000000;
    func_002A5B00(&D_005CAC90);
    while (D_00747A24 & 0x80000000) {
        func_002A6CA8(&D_005CAC90);
        func_002A6DA8(&D_005CAC90);
        switch (D_005CAC90.state) {
        case 0: GameInitObj_start(&D_005CAC90); break;
        case 1: func_002A5BB8(&D_005CAC90); break;
        case 2: GameLoop_stageClearToState3(&D_005CAC90); break;
        case 3: func_002A5EC0(&D_005CAC90); break;
        case 4: cGame_gameLoop(&D_005CAC90); break;
        case 5: func_002A67D0(&D_005CAC90); break;
        default: break;
        }
        cTaskWork_sleep(D_00752C00[1], 1);
    }
    cTaskWork_exit(D_00752C00[1]);
}
