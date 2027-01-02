/* sn-2.95.3-136 matched TU. */
/* SN C++: as plain C, 684 for 701 instructions. */
extern "C" {

#include "godhand/gameWork.h"
#include "godhand/cGameObj.h"
#include "godhand/pl00.h"
#include "godhand/cEm00.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/criStm.h"
#include "godhand/rand.h"
#include "godhand/motionSeq.h"
#include "godhand/newlibStdlib.h"

/* The footstep variant of the ground kind under the actor: 1..4, 0 for none. The switches on it
 * name 0 because retail's jump tables start there (five entries, 0x2C8280). */
static __inline__ int seq_groundSe(cGameObj *self)
{
    int g = self->groundKind;
    int k = 0;

    if (g == 2)
        k = 1;
    if (g == 3)
        k = 2;
    if (g == 4)
        k = 3;
    if (g == 6)
        k = 4;
    return k;
}

/* Retail makes two compares for the range test before the sound call, on two registers (0x2C86B8 to
 * 0x2C86C8). With actorId read in place they fold into one: 116 words differ. */
static __inline__ int seq_actorId(cGameObj *self)
{
    return self->actorId;
}

/* Child part idx of self, or 0. Retail has the result in one register and copies it to another
 * (0x2C8700, 0x2C87C8); with cGameObj_childAt called in place, 697 for 701 instructions. */
static __inline__ cParts *seq_childAt(cGameObj *self, int *frm, int idx)
{
    cParts *c = cGameObj_childAt(self, frm, idx);

    return c;
}

/* Runs the sequence keys of the playing motion for this frame; does nothing when seq is 0. The
 * speed keys set motionRate, unless bit 0x20 of motionFlags is set. The sound keys reached this
 * frame start their sounds: the footsteps of the player and the enemies follow the ground, and some
 * sounds the weapon held. The flag keys covering the frame build seqFlags. The effect keys reached
 * this frame fill seqEffect, unless bit 0 of seqEffectOff is set. */
__attribute__((section(".text.Motion_seq_ctr")))
void Motion_seq_ctr(cGameObj *self, SEQ_DATA_HEADER_1 *seq)
{
    float scale;
    unsigned int i;

    scale = D_007474A0.timeScale;
    if (D_007474A0.unk569 == 1)
        scale *= 0.5f;
    if (seq == 0)
        return;

    if (!(self->motionFlags & 0x20)) {
        int n;
        /* (char *): the key blocks are byte offsets from the header */
        SpdData *spd = (SpdData *)((char *)seq + seq->spdOfs);

        if (self->seqSpd != spd) {
            for (i = 0; i < 8; i++)
                self->seqEffectDone[i] = 0;
        } else {
            self->seqSpd = spd;         /* retail stores it only when equal (0x2C8080) */
        }
        n = seq->spdNum;
        if (n != 0) {
            self->motionRate = 1.0f;
            do {
                SpdData d;

                d = Motion_seq_readSpdData(spd, seq->spdKind);

                if (d.start <= self->motionFrame && self->motionFrame < d.end)
                    self->motionRate = d.rate;
                spd++;
            } while (--n != 0);
        }
    }

    {
        /* (char *): a byte offset from the header */
        MotionSeData *key = (MotionSeData *)((char *)seq + seq->seOfs);
        int n = seq->seNum;

        if (n != 0) {
            self->seBank = 0;
            self->seId = 0;
            self->seRand = 0;
            do {
                MotionSeData d;
                float frame;
                float start;

                d = Motion_seq_readSeData(key, seq->seKind);
                frame = self->motionFrame;
                start = d.start;

                if (start <= frame
                    && frame < start + self->motionStep * self->seqRate * scale
                    && self->seqFrame != frame) {
                    unsigned short se;
                    int kind;
                    cParts *part;
                    int frm[3];         /* cGameObj_childAt's dead count store (0x2C86EC) */

                    self->seBank = d.bank;
                    self->seRand = d.rand;
                    se = d.id + ((self->seBank & 0x30) << 4);
                    self->seId = d.id;
                    /* (unsigned char): the low byte read back (0x2C8204) */
                    kind = (unsigned char)self->seBank;
                    if (self->actorId == 0x100) {
                        switch (se) {
                        default:        /* left out or last, 0x2C8240 branches the other way */
                            break;
                        case 0x1E:
                        case 0x46:
                            switch (seq_groundSe(self)) {
                            case 0: break;
                            case 1: se = 0x48; break;
                            case 2: se = 0x55; break;
                            case 3: se = 0x52; break;
                            case 4: se = 0x4C; break;
                            }
                            switch (cCoreSave_getCostumeNo(&D_00569B70)) {
                            case 4:
                            case 5:
                                se = 0x109;
                                break;
                            }
                            break;
                        case 0x4A:
                            switch (seq_groundSe(self)) {
                            case 0: break;
                            case 1: se = 0x4B; break;
                            case 2: se = 0x57; break;
                            case 3: se = 0x54; break;
                            case 4: se = 0x4E; break;
                            }
                            switch (cCoreSave_getCostumeNo(&D_00569B70)) {
                            case 4:
                            case 5:
                                se = 0x10B;
                                break;
                            }
                            break;
                        case 0x113:
                        case 0x114:
                            if (func_003A5678(D_0044C400, self->kindName) == 0) {
                                cGameObj *sub = ((pl00 *)self)->sub698;    /* kindName is pl00 */

                                if (sub != 0) {
                                    /* The same ten ids in all three switches on a weapon. Those
                                     * beside default are a guess: retail has a table (0x2C8658),
                                     * and with fewer than nine ids the compiler makes none. */
                                    switch (sub->actorId) {
                                    case 0x361: case 0x363:
                                    default: se = 0x113; break;
                                    case 0x380: se = 0x17; break;
                                    case 0x362: case 0x379: se = 0x114; break;
                                    case 0x3B7: kind = 2; se = 0x23; break;
                                    case 0x3AF: kind = 2; se = 0xD5; break;
                                    case 0x375: case 0x377: case 0x378: se = 0x145; break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    /* & 0xFF: retail masks the result (0x2C8418) */
                    if (cGameObj_idInRange(self, 0x200, 0x300) & 0xFF) {
                        switch (se) {
                        case 0xAA:
                            switch (seq_groundSe(self)) {
                            case 0: break;
                            case 1: se = 0xAC; break;
                            case 2: se = 0xB9; break;
                            case 3: se = 0xB6; break;
                            case 4: se = 0xB0; break;
                            }
                            switch (self->emNo) {
                            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E:
                            case 0x218: case 0x220: case 0x221: case 0x222: case 0x223:
                            case 0x23B: case 0x245: case 0x246: case 0x247: case 0x250:
                            case 0x251: case 0x260: case 0x264: case 0x265: case 0x275:
                            case 0x276: case 0x278: case 0x279:
                                kind = 1;
                                se = self->seqSEBase + 0x11;
                                break;
                            }
                            break;
                        case 0xAE:
                            switch (seq_groundSe(self)) {
                            case 0: break;
                            case 1: se = 0xAF; break;
                            case 2: se = 0xBB; break;
                            case 3: se = 0xB8; break;
                            case 4: se = 0xB2; break;
                            }
                            switch (self->emNo) {
                            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E:
                            case 0x218: case 0x220: case 0x221: case 0x222: case 0x223:
                            case 0x23B: case 0x245: case 0x246: case 0x247: case 0x250:
                            case 0x251: case 0x260: case 0x264: case 0x265: case 0x275:
                            case 0x276: case 0x278: case 0x279:
                                kind = 1;
                                se = self->seqSEBase + 0x11;
                                break;
                            }
                            break;
                        case 0x113:
                        case 0x114:
                            if (func_003A5678(D_0044C408, self->kindName) == 0) {
                                cOmWeapon *w = ((cEm00 *)self)->unk6EC; /* kindName is cEm00 */

                                if (w != 0) {
                                    switch (w->base.actorId) {
                                    case 0x361: case 0x363: case 0x375: case 0x377:
                                    case 0x378: case 0x3AF:
                                    default: se = 0x113; break;
                                    case 0x380: se = 0x83; break;
                                    case 0x362: case 0x379: se = 0x114; break;
                                    case 0x3B7: kind = 2; se = 0x23; break;
                                    }
                                }
                            }
                            break;
                        case 0x111:
                        case 0x112:
                        case 0x11D:
                            if (func_003A5678(D_0044C408, self->kindName) == 0) {
                                cOmWeapon *w = ((cEm00 *)self)->unk6EC; /* kindName is cEm00 */

                                if (w != 0) {
                                    switch (w->base.actorId) {
                                    case 0x361: case 0x375: case 0x377: case 0x378:
                                    case 0x379: case 0x3AF:
                                    default: se = 0x111; break;
                                    case 0x362: se = 0x112; break;
                                    case 0x363: case 0x3B7: se = 0x11D; break;
                                    case 0x380: se = 0xEA; break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    if (!(d.flags & MOTIONSE_SKIPPABLE) || !self->seqSkip) {
                        part = 0;
                        if (seq_actorId(self) >= 0x200 && seq_actorId(self) < 0x300) {
                            if (self->emNo == 0x26A)
                                part = seq_childAt(self, frm, 16);
                            if (kind == 0 || kind == 2) {
                                /* (struct cObj *): the call takes the owner as one; also below */
                                cSnd_SeCall_2CBA48(&D_005FEE00, kind, se,
                                                   (struct cObj *)self, 0, part, 0, 0);
                            } else {
                                int k = cSnd_EmSeCheck(&D_005FEE00, self->emNo);

                                if (k != -1)
                                    cSnd_SeCall_2CBA48(&D_005FEE00, k, se,
                                                       (struct cObj *)self, 0, part, 0, 0);
                            }
                        } else {
                            switch (self->actorId) {
                            case 0x359:
                                part = seq_childAt(self, frm, 5);
                                break;
                            case 0x350:
                                part = seq_childAt(self, frm, 1);
                                break;
                            }
                            if (self->seRand != 0)
                                cSnd_SeCall_2CBA48(&D_005FEE00, kind, se + Rnd() % self->seRand,
                                                   (struct cObj *)self, 0, part, 0, 0);
                            else
                                cSnd_SeCall_2CBA48(&D_005FEE00, kind, se,
                                                   (struct cObj *)self, 0, part, 0, 0);
                        }
                    }
                }
                key++;
            } while (--n != 0);
        }
    }

    {
        /* (char *): a byte offset from the header */
        MotionQuad *key = (MotionQuad *)((char *)seq + seq->flagOfs);
        int n;

        self->seqFlags = 0;
        n = seq->flagNum;
        for (; n != 0; n--) {
            MotionQuad q;
            float frame;
            float start;
            float end;

            /* retail builds the key in one slot and copies it to q's (0x2C8894 to 0x2C88B0) */
            q = Motion_seq_readQuadData(key, seq->flagKind);
            frame = self->motionFrame;
            start = q.start;
            end = q.end;

            if ((start <= frame && frame <= end)
                || (frame <= end && end + self->motionStep * self->seqRate * scale < frame)
                || (start <= frame && frame < start + self->motionStep * self->seqRate * scale))
                self->seqFlags |= q.flags;
            key++;
        }
    }

    if (!(self->seqEffectOff & 1)) {
        /* (char *): a byte offset from the header */
        MotionEffectData *key = (MotionEffectData *)((char *)seq + seq->entryOfs);
        unsigned int num = 0;
        int n = seq->entryNum;

        for (; n != 0; n--) {
            MotionEffectData e;
            float frame;
            float start;

            e = Motion_seq_readEffectData(key, seq->entryKind);
            frame = self->motionFrame;
            start = e.start;

            if (start <= frame && frame < start + self->motionStep * self->seqRate * scale
                && num < 8 && !(self->seqEffectDone[num] & 0x80)) {
                self->seqEffect[num].handle = e.handle;
                self->seqEffect[num].id = e.id;
                self->seqEffect[num].part = e.part;
                self->seqEffect[num].kind = e.kind;
                self->seqEffect[num].flags = e.flags;
                self->seqEffectDone[num] |= 0x80;
                num++;
            }
            key++;
        }
        self->seqEffectNum = num;
    }
    self->seqFrame = self->motionFrame;
    self->seqRate = self->motionRate;
}

}
