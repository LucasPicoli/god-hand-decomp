/* include/godhand/roomStart.h - the per-system resets a room start (func_002A5EC0) calls whose
 * units have no header of their own, and the globals it passes that no header declares. */
#ifndef GODHAND_ROOMSTART_H
#define GODHAND_ROOMSTART_H

#include "godhand/cActionButton.h"
#include "godhand/globals.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cWorldTime.h"
#include "godhand/texBank.h"

struct BankCursor;

extern ArenaResult D_00568240;
extern void *D_003C2648;
extern char D_00586C00[];
extern char D_00583EC0[];               /* the door jump record cDoor_aimJump fills */
extern char D_0044AD68[];               /* names SearchData looks up: D_0044AD68 to D_0044AD80 */
extern char D_0044AD70[];
extern char D_0044AD78[];
extern char D_0044AD80[];

void func_002D9BC8(void *a0);
void func_002BF150(void *a0);
void func_001FDF88(void *a0);
void func_002993A0(void *a0);           /* assembly */
void func_00299860(void *a0);           /* a0 is not read; retail passes it (0x2A633C) */
/* Copies filter preset n (0 to 5) into the screen filter's values; a0 is not read. */
void *func_002A2818(void *a0, int n);
void func_0031CC48(void);
void func_002A71B0(void);
void func_0031D1B0(void);
void func_00307A60(void *p);
void func_0031C4E0(void);
void func_0031BE78(void *a0);
void func_0031C1D0(void *dest, char *src);
void Obj0000_Set_Short_00_1FFE08(char *a0);
void func_001509A0(char *base);
int func_00150C10(struct BankCursor *c, char *str, int mode);

#endif
