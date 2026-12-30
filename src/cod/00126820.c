/* sn-2.95.3-136 matched TU. */

#include "godhand/cMessage.h"
#include "godhand/cIDBase.h"
#include "godhand/vu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cMessCommon.h"
#include "godhand/globals.h"
#include "godhand/gameWork.h"
#include "godhand/heapArena.h"
#include "godhand/libcdvd.h"
#include "godhand/newlibString.h"
#include "godhand/cIDBaseScreen.h"
#include "godhand/cMessDrawFontCode.h"

extern void func_002B2438(cMessageWin *win);
extern unsigned int D_007474A8;

/* Update every open message window unless the lock bit is set; a window in mode 7 is deleted. */

#define MESS_LOCK        0x80000        /* D_00747A78 bit: windows frozen */
#define MESS_KIND_ONESHOT  7            /* window mode that goes away after its update */

__attribute__((section(".text.cMessage_updateAll")))
void cMessage_updateAll(cMessage *self) {
    cMessageWin *win;
    if (D_00747A78 & MESS_LOCK) return;
    win = self->head;
    while (win) {
        func_002B2438(win);
        /* xor spelling: retail tests with xori + branch, a plain == hoists the 7 into a register */
        if ((win->mode ^ MESS_KIND_ONESHOT) == 0) {
            win = cMessage_releaseWin(self, win);
        } else {
            win = win->next;
        }
    }
}

extern void func_00144C90(cIDBaseScreen *self);

/* Reset the screen object: restart all seven display blocks and clear the cursor words. */
__attribute__((section(".text.ScrObj_reset")))
void ScrObj_reset(cIDBaseScreen *self) {
    unsigned short i;
    func_00144C90(self);
    for (i = 0; i < SCR_ROW_NUM; i++) {
        cIDBase_resetAnim(&self->row[i].id);
    }
    cIDBase_resetAnim(&self->extraA.id);
    cIDBase_resetAnim(&self->extraB.id);
    SCR_STORE(short, self->phase, 0);
    SCR_STORE(short, self->step, 0);
    SCR_STORE(unsigned int, self->flags, 0);
    SCR_STORE(short, self->timer, D_003BD70C);
}

/* Enemy slot upkeep: with no key held count the cooldown down, then release the slot; a held key picks the slot kind. */
#define PAD_KEY_A     0x10      /* D_007474A8 bit: first button held */
#define PAD_KEY_B     0x80      /* D_007474A8 bit: second button held */
#define PAD_KEY_ANY   (PAD_KEY_A | PAD_KEY_B)

/* The enemy record: the slot cooldown at 0x1658. */
typedef struct EmSlotObj {
    char unk0000[0x1658];
    int cooldown;                       /* 0x1658 frames before the slot is released */
} EmSlotObj;


extern void func_001268F0(EmSlotObj *self);
extern void SetFirstFreeSlot_Field_1644_1268B0(EmSlotObj *self, int kind);

__attribute__((section(".text.cEm00_updateSlotCooldown")))
void cEm00_updateSlotCooldown(EmSlotObj *self) {
    unsigned int keys = D_007474A8;
    if ((keys & PAD_KEY_ANY) == 0) {
        if (self->cooldown != 0) {
            self->cooldown = self->cooldown - 1;
        } else {
            func_001268F0(self);
        }
    } else if (keys & PAD_KEY_A) {
        func_001268F0(self);
        SetFirstFreeSlot_Field_1644_1268B0(self, 2);
    } else if (keys & PAD_KEY_B) {
        SetFirstFreeSlot_Field_1644_1268B0(self, 1);
    }
}

/* Sphere constructor: run the base one, then set the sphere table, body matrix, state, centre and radius. */



#define CSOLID_CENTER_OFFSET  0x50      /* cCollisionSolidObj.center, for the VU0 store */
#define CSOLID_UNK60_OFFSET   0x60      /* cCollisionSolidObj.unk60 */

__attribute__((section(".text.cCollisionSolid_constructSphere")))
cCollisionSolidObj *cCollisionSolid_constructSphere(cCollisionSolidObj *self, const struct cMatrix *body,
                                                    const cVec *center, float radius) {
    cVec *dst;
    cCollisionSolid(self);
    dst = &self->center;
    self->vt = &D_0041D7E0;
    self->body = body;
    VU0_SQC2_VF0(self, CSOLID_CENTER_OFFSET);
    VU0_SQC2_VF0(self, CSOLID_UNK60_OFFSET);
    self->state = CSOLID_STATE_SPHERE;
    cVec_copy3(dst, center);
    self->radius = radius;
    return self;
}

/* Read the whole file named by D_0044C0B8 from the disc into a fresh buffer kept at 0x4C0, then wait for the read. */
#define CD_SECTOR_SHIFT  11             /* 2048 byte sectors */
#define CD_SECTOR_MASK   0x7FF
#define CD_BUF_ALIGN     0x40

typedef struct FileLoader {
    char unk000[0x4C0];
    void *buf;                          /* 0x4C0 the file's contents */
} FileLoader;

extern int sceCdSync(int mode);

__attribute__((section(".text.FileLoader_readWholeFile")))
void FileLoader_readWholeFile(FileLoader *self) {
    sceCdRMode mode;
    sceCdlFILE file;
    unsigned int sectors;
    func_003A52F0(&mode, 0, sizeof(mode));
    mode.spindlctrl = 1;
    func_00398B90(&file, D_0044C0B8);
    sectors = (file.size + CD_SECTOR_MASK) >> CD_SECTOR_SHIFT;
    self->buf = _MemoryAlloc(sectors << CD_SECTOR_SHIFT, CD_BUF_ALIGN, D_003C3CF0);
    sceCdRead(file.lsn, sectors, self->buf, &mode);
    sceCdSync(0);
}

/* Message window: take the code at cmd, set the timer to cmdTime plus its ticks, note the next
 * code, drop two flags, redraw. */

#define MWIN_FLAG_A  0x2        /* flags bit cleared after a code is taken */
#define MWIN_FLAG_B  0x4        /* flags bit cleared after a code is taken */

extern void MessWin_closeIfNoEndCode(cMessageWin *self);
extern void func_002B45E8(cMessageWin *self);

__attribute__((section(".text.cMessageWin_takeCode")))
int cMessageWin_takeCode(cMessageWin *self) {
    int pen;
    int size;
    pen = self->cmdTime + cScriptCmd_getTicks(self->cmd);
    size = cMessCommon_getCodeSize(self->cmd->code);
    self->timer = pen;
    self->penB = pen;
    /* cast: the script is also a stream of 16-bit codes */
    self->nextCode = (unsigned short *)self->cmd + size;
    self->codeNum++;
    self->flags &= ~MWIN_FLAG_A;
    self->flags &= ~MWIN_FLAG_B;
    MessWin_closeIfNoEndCode(self);
    func_002B45E8(self);
    return 0;
}
