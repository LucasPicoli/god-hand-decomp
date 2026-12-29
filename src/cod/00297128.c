/* sn-2.95.3-136 matched TU. */

#include "godhand/cEvent.h"
#include "godhand/cCoreSave.h"
#include "godhand/globals.h"
#include "godhand/player.h"
#include "godhand/heapArena.h"
#include "godhand/cDvd.h"
#include "godhand/newlibStdio.h"

extern int D_003C2F84;
extern int D_003C2558;
extern unsigned int D_00747A84[];
extern unsigned int D_00747A80;
extern int D_00586B30[];
extern char D_00586AB0[];
extern unsigned char D_00604700[];
extern char D_00747470[];
extern void cEvent_releaseWork(cEvent *);
extern void cScenario_moveObjPos(int, char *, float, float, float, float);
extern void func_0();
extern void ClearDisplayText_2974F0(cEvent *);
extern void func_00297660(cEvent *);
extern void cEmSetParam_setEmAll(char *);
extern void Set_bg_mode(int, int, int, int);
extern void classFADE_start(char *, int, int, int, int, int, int);
extern void cNowLoading_exitTask(int);

/* Start reading the cutscene's display text; mark the record once the data
 * pointer has been filled in. */
__attribute__((section(".text.cEvent_startLoadText")))
void cEvent_startLoadText(cEvent *self) {
    char name[0x20];
    char *fmt = D_0044A960;
    func_003A6C58(name, fmt, func_00297B80(self));
    /* raw store: the typed member lets the D_003C3CF0 load float above it */
    *(int *)((char *)self + CEVENT_OFFSET(textData)) = 0;
    /* (void **): ReadAlloc's out-parameter is void ** (retail PPv); textData is typed */
    self->loadHandle =
        cDvd_ReadAlloc(&D_00583F20, name, (void **)&self->textData, D_003C3CF0, 0, 0, 0, 0);
    if (self->textData != 0) {
        self->flags |= CEVENT_F_TEXT_DATA;
    }
}

/* Tear the cutscene down: free its data, clear objFlags' GAMEOBJ_OBJ_SUSPEND
 * and 0x2 bits on the player, the jacket and the player's partner (sub6A8),
 * put the player back, clear the cutscene globals and restore the screen. */
__attribute__((section(".text.cEvent_endPlay")))
void cEvent_endPlay(cEvent *self) {
    pl00 *player;
    cGameObj *jacket;
    cGameObj *partner;
    unsigned long flagsA;
    unsigned long flagsB;
    unsigned long shiftB;
    unsigned long shiftA;
    unsigned long fadeBit;
    unsigned long selfByte0;
    long bit0A;
    long bit0B;
    unsigned int objFlags;
    unsigned int jacketFlags;
    cEventTextHdr *text;
    char *res;

    cEvent_releaseWork(self);
    text = self->textData;
    if (text != 0) {
        cHeap_free(cHeap_ownerOf(text), text);
    }
    D_00569B70.data->flags &= ~0x40000000;
    player = (pl00 *)Getplayer();
    jacket = GetJacket();
    objFlags = player->base.objFlags & ~GAMEOBJ_OBJ_SUSPEND;
    player->base.objFlags = objFlags & 0xFFFFFFFD;
    if (jacket != 0) {
        jacketFlags = jacket->objFlags & ~GAMEOBJ_OBJ_SUSPEND;
        jacket->objFlags = jacketFlags & 0xFFFFFFFD;
    }
    partner = player->sub6A8;
    if (partner != 0) {
        partner->objFlags &= ~GAMEOBJ_OBJ_SUSPEND;
        player->sub6A8->objFlags &= 0xFFFFFFFD;
    }
    cScenario_moveObjPos(D_003C2F84, (char *)player, self->pos[0], self->pos[1], self->pos[2], self->angle);
    /* D_00747A84[-3] is D_00747A78: the negative index is what puts retail's
     * single base register on D_00747A84. */
    D_00747A84[0] &= 0xDFFFFFFF;
    D_00747A84[-3] = (D_00747A84[-3] | 0x40000000) & 0xFFDFFFFF;
    selfByte0 = *(unsigned char *)&self->flags;
    if ((selfByte0 >> 7) != 0) {
        func_0(cEvent_nullStr00);
        ClearDisplayText_2974F0(self);
        res = (char *)self->resData;
        if (res != 0) {
            cHeap_free(cHeap_ownerOf(res), res);
        }
        self->resData = 0;
    }
    func_00297660(self);
    flagsA = D_00586B30[1];
    shiftA = flagsA >> 6;
    fadeBit = shiftA & 1;
    if (fadeBit != 0) goto skip;
    if ((flagsA & 0x800) != 0) goto skip;
    bit0A = flagsA & 1;
    if (bit0A != 0) goto skip;
    cEmSetParam_setEmAll(D_00586AB0);
    Set_bg_mode(1, D_00604700[0], D_00604700[1], D_00604700[2]);
    D_00747A80 &= 0xFDFFFFFF;
    classFADE_start(D_00747470, 0, 8, 0, 0xFF000000, 0, 15);
    D_005CAE40 = 15;
skip:
    flagsB = D_00586B30[1];
    bit0B = flagsB & 1;
    if (bit0B != 0) {
        D_00747A80 &= 0xFDFFFFFF;
    }
    shiftB = flagsB >> 6;
    bit0A = shiftB & 1;
    if (bit0A == 0) {
        cNowLoading_exitTask(D_003C2558);
    }
}
