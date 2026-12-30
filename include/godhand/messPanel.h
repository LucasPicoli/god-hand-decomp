/* include/godhand/messPanel.h - drawing a message window (cMessageWin) as a panel: a frame with a
 * pointer tail and its text (sn code at 0x201A00, 0x2B1890, 0x2B1C80).
 */
#ifndef GODHAND_MESSPANEL_H
#define GODHAND_MESSPANEL_H

#include "godhand/cMessage.h"

#define PANEL_F_FRAME   0x08            /* flags: draw the frame */
#define PANEL_F_TEXT    0x10            /* flags: draw the text */
#define PANEL_F_COLOUR  0x20            /* flags: draw the text in colour 0x94 */

extern void func_002B1890(cMessageWin *self);
extern void func_002B1C80(cMessageWin *self);

#endif /* GODHAND_MESSPANEL_H */
