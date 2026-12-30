#include "godhand/messPanel.h"

__attribute__((section(".text.func_002B17F8")))
void func_002B17F8(cMessageWin *panel)
{
    panel->curX = panel->savedX;
    panel->curY = panel->savedY;
    func_002B1C80(panel);
}
