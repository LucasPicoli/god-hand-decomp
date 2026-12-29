/* include/godhand/menuKey.h - the menu keys in the pad words of D_007474A0 (trg, rep)
 * and the menu sound effects.
 *
 * Each direction sets one bit for the pad and one for the stick. The options panels
 * (00166bb8.c, 00167908.c) move through their rows with UP and DOWN and change the
 * picked setting with LEFT and RIGHT, which is how these names were assigned.
 */
#ifndef GODHAND_MENUKEY_H
#define GODHAND_MENUKEY_H

#define MENU_KEY_UP         0x0001000001000000L
#define MENU_KEY_DOWN       0x0002000002000000L
#define MENU_KEY_LEFT       0x0004000008000000L
#define MENU_KEY_RIGHT      0x0008000004000000L
#define MENU_KEY_LEFTRIGHT  (MENU_KEY_LEFT | MENU_KEY_RIGHT)
/* LEFT and RIGHT plus one more source each (bits 46 and 47); the poker double-up choice moves on these. */
#define MENU_KEY_LEFTRIGHT_ALL 0x000CC0000C000000L
#define MENU_KEY_OK         0x10000000L
#define MENU_KEY_BACK       0x20000000L
#define MENU_KEY_CLOSE      0x200000L
/* The page keys: the sub-screen menu steps through the open stages with them. */
#define MENU_KEY_PAGE_PREV  0x1000000000L
#define MENU_KEY_PAGE_NEXT  0x10000000000L

#define MENU_SE_MOVE        0x15F
#define MENU_SE_OK          0x15E
#define MENU_SE_BACK        0x161
#define MENU_SE_PAGE        0x164   /* a page key turned the page */

/* UP and DOWN plus bits 44 and 45; func_001EA1F8 tests both (0x1EA3A8) and UP alone (0x1EA3D0). */
#define MENU_KEY_UP_ALL     0x0001100001000000L
#define MENU_KEY_DOWN_ALL   0x0002200002000000L
/* The same pair for LEFT and RIGHT (0x1E34B0-0x1E34BC, 0x1E34F0-0x1E34FC). */
#define MENU_KEY_LEFT_ALL   0x0004400008000000L
#define MENU_KEY_RIGHT_ALL  0x0008800004000000L

#endif
