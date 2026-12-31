/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/TrackSet.h"
#include "godhand/cOmBase.h"
#include "godhand/gameWork.h"
#include "godhand/cIDManager.h"

/* cOmBase's initial method adds this actor id to the track set; what the actor is isn't known. */
#define TRACK_ACTOR_359   0x359

/* Tests of a slot's state word. The helpers and their names are our guess (written out at the
 * test: 1052 for 1049 instructions for bit 31, 23 words differ for the shown bit). */
static __inline__ int TrackState_isGone(const int *state) { return *state < 0; }
static __inline__ int TrackState_isShown(const int *state) { return *state & TRACK_STATE_SHOWN; }

/* Texture `no` of pair 0xD and the icon's rectangle for slot i. A macro: as an inline function,
 * 1232 for 1049 instructions. */
#define TRACK_ICON(no, a, b, c, d)                                    \
    self->tex[i] = cIDManager_getTexAddr(*D_003C2384, 0xD, (no));     \
    self->unk308[i].unk4 = (a);                                       \
    self->unk308[i].unk0 = (b);                                       \
    self->unk308[i].unkC = (c);                                       \
    self->unk308[i].unk8 = (d)

/* Update the bosses' gauges for one frame. Nothing is done while the displays are hidden or bit 31
 * of unk58C is set. Else the finished actors are taken out, and nothing more is done before the
 * data is loaded. A slot whose object has a hit point maximum and whose state bit 31 is clear gets
 * its icon on first sight; each frame its bar and trail follow the hit points (a change asks for
 * the slot to be drawn first) and its row eases to its place. The window's third entry is then
 * shown, unless the first slot holds actor 0x359, which also moves the window's target by -10. The
 * window slides to its target while slots are in use; else it slides out to x -100, with y brought
 * down to unk98. Last the reorder delay counts down and the window moves. Until the set is ready,
 * the rows are held at y -100 and the window at x -100. */
__attribute__((section(".text.func_0013F5D0")))
void func_0013F5D0(TrackSet *self)
{
    /* an array: retail keeps the three on the stack (sw to 0, 4 and 8($sp) at 0x140120 to
     * 0x140140); as three pointers, 1052 for 1049 instructions */
    cIDBaseEnt *ent[3];
    float step;
    unsigned short i;

    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) return;
    if (GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) return;
    func_00140860(self);
    if (self->data == 0) return;

    step = 36.0f / self->count;
    if (step > 14.0f) step = 14.0f;

    for (i = 0; i < self->count; i++) {
        cOmBase *obj = self->obj[i];
        float ratio;

        if (obj == 0 || obj->hpMax == 0 || TrackState_isGone(&self->state[i])) continue;

        if (!TrackState_isShown(&self->state[i])) {
            switch (obj->emNo) {
            case 0x20B:
                TRACK_ICON(4, 0.405f, 0.625f, 0.4305f, 0.6875f);
                break;
            case 0x208:
                TRACK_ICON(5, 0.51f, 0.625f, 0.5445f, 0.6875f);
                break;
            case 0x21C:
                TRACK_ICON(6, 0.635f, 0.625f, 0.6715f, 0.6875f);
                break;
            case 0x215:
                TRACK_ICON(3, 0.28f, 0.625f, 0.3005f, 0.6875f);
                break;
            case 0x275:
                TRACK_ICON(0xD, 0.155f, 0.758f, 0.1715f, 0.8125f);
                break;
            case 0x276:
                TRACK_ICON(0x15, 0.155f, 0.758f, 0.1715f, 0.8125f);
                break;
            case 0x278:
                TRACK_ICON(0xC, 0.897f, 0.625f, 0.9335f, 0.6875f);
                break;
            case 0x279:
                TRACK_ICON(0x18, 0.897f, 0.625f, 0.9335f, 0.6875f);
                break;
            case 0x270:
                TRACK_ICON(8, 0.772f, 0.625f, 0.8085f, 0.6875f);
                break;
            case 0x271:
                TRACK_ICON(0xA, 0.897f, 0.625f, 0.9335f, 0.6875f);
                break;
            case 0x272:
                TRACK_ICON(9, 0.53f, 0.625f, 0.5485f, 0.6875f);
                break;
            case 0x273:
                TRACK_ICON(0xB, 0.04f, 0.758f, 0.0585f, 0.8125f);
                break;
            case 0x274:
                TRACK_ICON(7, 0.655f, 0.625f, 0.6735f, 0.6875f);
                break;
            case 0x217:
                TRACK_ICON(0x11, 0.772f, 0.625f, 0.8085f, 0.6875f);
                break;
            case 0x213:
                TRACK_ICON(0x10, 0.635f, 0.625f, 0.6715f, 0.6875f);
                break;
            case 0x20E:
                TRACK_ICON(0xF, 0.897f, 0.625f, 0.9335f, 0.6875f);
                break;
            case 0x209:
                TRACK_ICON(0x12, 0.51f, 0.758f, 0.5445f, 0.8125f);
                break;
            case 0x21F:
                TRACK_ICON(0x13, 0.28f, 0.625f, 0.3005f, 0.6875f);
                break;
            case 0x211:
                TRACK_ICON(0x14, 0.405f, 0.758f, 0.4305f, 0.8125f);
                break;
            case 0x244:
                TRACK_ICON(0x17, 0.155f, 0.625f, 0.1715f, 0.6875f);
                break;
            case 0x24F:
                TRACK_ICON(0x19, 0.655f, 0.758f, 0.6735f, 0.8125f);
                break;
            default:
                if (self->obj[i]->actorId == TRACK_ACTOR_359) {
                    TRACK_ICON(0x16, 0.28f, 0.758f, 0.3005f, 0.8125f);
                    break;
                }
                /* fall through */
            case 0x214:
                TRACK_ICON(2, 0.155f, 0.625f, 0.1715f, 0.6875f);
                break;
            }

            self->unk2E8[i] = (float)self->obj[i]->hp / (float)self->obj[i]->hpMax;
            if (i == 0) {
                cIDBase_getIDWork(&self->slot[i].base, 0)->colorBase.c[3] = 0x80;
            } else {
                cIDBase_getIDWork(&self->slot[i].base, 0)->colorBase.c[3] = 0x20;
            }
            self->unk270[i].pos.y = cIDBase_getIDWork(&self->base, 0)->posY;
            /* SetBit: written as |=, 2 words differ */
            SetBit(&self->state[i], TRACK_STATE_SHOWN_BIT);
        }

        ent[0] = cIDBase_getIDWork(&self->slot[i].base, 0);
        ent[1] = cIDBase_getIDWork(&self->slot[i].base, 1);
        ent[2] = cIDBase_getIDWork(&self->slot[i].base, 2);
        ent[1]->f70[1] = self->unk308[i].unk0;
        ent[1]->f70[0] = self->unk308[i].unk4;
        ent[1]->f70[3] = self->unk308[i].unk8;
        ent[1]->f70[2] = self->unk308[i].unkC;

        /* clear above and not set since; retail still tests it (0x14018C) */
        if (TrackState_isGone(&self->state[i])) {
            if (self->unk2C0[i] >= 0.0001f) {
                self->unk2C0[i] *= 0.8f;
            } else {
                self->unk2C0[i] = 0.0f;
            }
        }

        ratio = (float)self->obj[i]->hp / (float)self->obj[i]->hpMax;
        if (self->unk2E8[i] != ratio) {
            self->unk2FC[i] = 30;
            if (self->slotPtr[0] != &self->slot[i]) {
                func_00140718(self, i, 0);
            }
        }
        if (self->slotPtr[0] == &self->slot[i]) {
            cIDBase_getIDWork(&self->base, 1)->tex = self->tex[i];
        }
        ent[1]->sclX = ratio;
        ent[2]->sclX = self->unk2D4[i];
        if (self->unk2FC[i] == 0) {
            self->unk2D4[i] -= (self->unk2D4[i] - ratio) * 0.07f;
        } else {
            self->unk2FC[i]--;
        }
        self->unk2E8[i] = ratio;

        self->unk270[i].pos.y += (cIDBase_getIDWork(&self->base, 0)->src->posY + step * i + 14.0f
                                  - self->unk270[i].pos.y) * 0.5f;
        ent[0]->posX = i * 6.0f + 75.0f;
        ent[0]->posY = self->unk270[i].pos.y;
        if ((self->flags & TRACKSET_READY) == 0) {
            self->unk270[i].pos.y = -100.0f;
        }
        cIDBase_move(&self->slot[i].base);
    }

    cIDBase_getIDWork(&self->base, 2)->flags &= ~IDENT_FLAG_NO_DRAW;
    self->unk94 = cIDBase_getIDWork(&self->base, 0)->src->posX;
    self->unk98 = cIDBase_getIDWork(&self->base, 0)->src->posY;

    if (self->obj[0] != 0) {
        switch (self->obj[0]->emNo) {
        case 0x208:
        case 0x209:
        case 0x20B:
        case 0x20E:
        case 0x211:
        case 0x213:
        case 0x214:
        case 0x215:
        case 0x217:
        case 0x21C:
        case 0x21F:
        case 0x270:
        case 0x271:
        case 0x272:
        case 0x273:
        case 0x274:
        case 0x275:
        case 0x276:
        case 0x278:
            break;
        default:
            if (self->obj[0]->actorId == TRACK_ACTOR_359) {
                cIDBase_getIDWork(&self->base, 2)->flags |= IDENT_FLAG_NO_DRAW;
                self->unk94 -= 10.0f;
                self->unk98 -= 10.0f;
            }
            break;
        }
    }

    if (self->count != 0) {
        cIDBase_getIDWork(&self->base, 0)->posX += 10.0f;
        if (self->unk94 <= cIDBase_getIDWork(&self->base, 0)->posX) {
            cIDBase_getIDWork(&self->base, 0)->posX = self->unk94;
        }
        cIDBase_getIDWork(&self->base, 0)->posY += 10.0f;
        if (self->unk98 <= cIDBase_getIDWork(&self->base, 0)->posY) {
            cIDBase_getIDWork(&self->base, 0)->posY = self->unk98;
        }
    } else {
        cIDBase_getIDWork(&self->base, 0)->posX -= 10.0f;
        if (cIDBase_getIDWork(&self->base, 0)->posX <= -100.0f) {
            cIDBase_getIDWork(&self->base, 0)->posX = -100.0f;
        }
        cIDBase_getIDWork(&self->base, 0)->posY -= 10.0f;
        if (cIDBase_getIDWork(&self->base, 0)->posY <= self->unk98) {
            cIDBase_getIDWork(&self->base, 0)->posY = self->unk98;
        }
    }

    if ((self->flags & TRACKSET_READY) == 0) {
        cIDBase_getIDWork(&self->base, 0)->posX = -100.0f;
    }
    self->wait--;
    if (self->wait < 0) {
        self->wait = 0;
    }
    cIDBase_move(&self->base);
}
