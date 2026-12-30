/* include/godhand/CustomIDPanel.h - CustomID panel helpers (0x1DE4F8.., 0x1ECE30..).
 *
 * The panels keep 0x7C-byte CustomIDWork records from +0x60. Their slot and
 * digit tables live in rodata and are copied whole into locals (ldl/ldr,
 * sdl/sdr), so they are declared as structs. Colours are COLs (CustomIDWork.h);
 * the panels build them in an uninitialised bitfield struct, one byte at a
 * time, and pass COL_FROM_WORD(*(unsigned int *)&col).
 * Kept apart from CustomIDWork.h because older callers declare these
 * methods with other parameter types.
 */
#ifndef GODHAND_CUSTOMIDPANEL_H
#define GODHAND_CUSTOMIDPANEL_H

#include "godhand/CustomIDWork.h"
#include "godhand/cIDBase.h"

typedef struct { int w[5]; } CustomIDSlotTbl;
typedef struct { int w[8]; } CustomIDSlotTbl8;
typedef struct { int w[5][2]; } CustomIDDigitTbl;
typedef struct { unsigned int r:8, g:8, b:8, a:8; } CustomIDColor;

extern void CustomIDWork_SetOffsetPosX(CustomIDWork *work, int x);
extern void CustomIDWork_SetMoveOffsetPosX(CustomIDWork *work, int from, int to,
                                           unsigned short frames);
extern void CustomIDWork_SetOffsetPosY(CustomIDWork *work, int y);
extern void CustomIDWork_SetMoveOffsetPosY(CustomIDWork *work, int from, int to,
                                           unsigned short frames);
extern void CustomIDWork_SetScaleAnimSin(CustomIDWork *work, unsigned short frames, float from,
                                        float to);
extern void CustomIDWork_ResetScaleAnim(CustomIDWork *work);
extern void CustomIDWork_ResetColorAnim(CustomIDWork *work);
extern void CustomIDWork_SetDisp(CustomIDWork *work, int disp);
extern void CustomIDWork_SetLocalPosY(CustomIDWork *work, int y);
extern void CustomIDWork_SetMessNo(CustomIDWork *work, int no);
extern void CustomIDWork_SetNumber(CustomIDWork *work, int n);
extern void SetCustomIDDispOneOrAll_1DD258(char *self, int id, int disp);
extern void SetCustomIDDispOneOrAll_1F29C0(void *self, int id, int disp);
extern void CustomIDWork_SetNoDisp(CustomIDWork *work, int noDisp);
extern void CustomIDWork_SetChildNoDisp(CustomIDWork *work, int noDisp);

extern CustomIDSlotTbl8 D_0042B678;
extern CustomIDSlotTbl8 D_0042B698;
extern CustomIDDigitTbl D_0042BD70;

/* The coliseum battle's id screen (func_001F2708 builds id, work, id2 and sub, 0x1F271C to
 * 0x1F2784). The three step records at 0x918 are read at 0x1F2D90, 0x1F313C and 0x1F32C4. */
typedef struct IdUiAnim {
    int state;
    int timer;
} IdUiAnim;

typedef struct IdUi {
    int flags;                                  /* 0x000 */
    char unk004[0xC];
    cIDBaseObj id;                              /* 0x010 */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork work[0x12];                    /* 0x060 */
    IdUiAnim anim[3];                           /* 0x918 */
    cIDBaseObj id2;                             /* 0x930 */
    char unk978[0x980 - 0x930 - sizeof(cIDBaseObj)];
    CustomIDWork sub[3];                        /* 0x980 */
} IdUi;                                         /* 0xAF4 */

typedef char IdUi_anim_check[((int)&((IdUi *)0)->anim == 0x918) ? 1 : -1];
typedef char IdUi_id2_check[((int)&((IdUi *)0)->id2 == 0x930) ? 1 : -1];
typedef char IdUi_sub_check[((int)&((IdUi *)0)->sub == 0x980) ? 1 : -1];

/* Constructor of the coliseum battle's panel; returns self. */
IdUi *func_001F2708(IdUi *self);
/* The first two animations: each does nothing while its flags bit (0, 1) is clear
 * (001f2d60.c, 001f3118.c). */
void func_001F2D60(IdUi *self);
void func_001F3118(IdUi *self);
/* Fade element 4 in, then pulse its alpha; nothing while flags bit 2 is clear (001f32a0.c). */
void func_001F32A0(IdUi *self);

#endif
