/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndSeParam.h"
#include "godhand/capVu0.h"
#include "godhand/rand.h"
#include "godhand/seqNode.h"
#include "godhand/gameWork.h"

/* Starts a voice. Key 0 with key1 in the listed numbers becomes key 3, key1 less 200. Looks up the
 * sound-effect entry; when free[1] isn't 0, adds 0 to free[1] to key1, and when free[3] isn't 0
 * too, steps on past keys func_002CBD10 answers 1 for and records the one it takes. With free[2]
 * set, the sound is dropped when func_002CBF78 gives a voice with flags bit 0, or one with the same
 * delay at least as near the listener (a farther one is unlinked). Sets the output kind and flags,
 * then takes a driver handle and links the voice. Returns the handle, or 0. */
__attribute__((section(".text.cSndSeVoice_Setup")))
int cSndSeVoice_Setup(cSndSeVoice *v, short key0, short key1, int flags, int delay)
{
    SndSeParam p;
    short base;
    unsigned char n;
    unsigned char limit;
    int blocked;
    int i;
    cSndSeVoice *other;
    unsigned long sys;

    if (key0 == 0) {
        if ((key1 >= 200 && key1 <= 232) || (key1 >= 0xEE && key1 <= 0xEF)
            || (key1 >= 0xF2 && key1 <= 0xF3) || (key1 >= 0xF8 && key1 <= 0xF9)
            || key1 == 0xEA || key1 == 0x109 || key1 == 0x10B) {
            key0 = 3;
            key1 -= 200;
        }
    }
    if (cSnd_SeCheckParam(v, key0, key1, &p) == -1) {
        v->handle = 0;
        return 0;
    }
    /* The row's FREE bytes and 0x24 to 0x26 hold the voice's settings: free[0] flags (bit 0x80
     * sets voice flag 4), free[1] the random key range, free[2] the priority limit, free[3] the
     * number of recent keys to avoid. n and limit are unsigned: retail loads them with lbu
     * (0x2CE0CC, 0x2CE0D8) and keeps them over the second cSnd_SeCheckParam, which fills p
     * again (0x2CE144). */
    n = p.free[1];
    base = key1;
    limit = p.free[3];
    if (n != 0) {
        key1 += irand() % (n + 1);
        if (cSnd_SeCheckParam(v, key0, key1, &p) == -1) {
            v->handle = 0;
            return 0;
        }
    }
    if (limit != 0) {
        for (i = 0; i < n; i++) {
            /* (int): func_002CBD10 and cSnd_SeRecentPush take the object as an int key */
            if (func_002CBD10(&D_005FEE00, key0, key1, (int)v->obj, base, base + n, limit) == 1) {
                key1++;
                if (key1 > base + n)
                    key1 = base;
            } else {
                /* (int): the same key */
                cSnd_SeRecentPush(&D_005FEE00, key0, key1, (int)v->obj);
                break;
            }
        }
    }
    if (p.free[2] != 0) {
        /* (unsigned char): retail loads free[2] with lbu here (0x2CE1C0), with lb for the test
         * above (0x2CE1B4) */
        other = func_002CBF78(&D_005FEE00, v, key0, key1, 2, (unsigned char)p.free[2]);
        blocked = 0;
        if (other != 0) {
            if (other->flags & 1) {
                blocked = 1;
            } else if (other->delay == v->delay) {
                if (capVu0LengthAB(&D_005FEE00.listenPos, other->pos)
                    > capVu0LengthAB(&D_005FEE00.listenPos, v->pos)) {
                    cSndSeVoice_Unlink(other);
                } else {
                    blocked = 1;
                }
            }
        }
        if (blocked == 1) {
            v->handle = 0;
            return 0;
        }
    }
    if (flags & 0x20000) {
        if (p.srdType != 0) {
            v->kind = 3;
        } else {
            v->kind = 0;
        }
    } else if (SdeSystemOutModeGet() != 0) {
        switch (p.srdType) {
        case 0:
        case 1:
            v->kind = 0;
            break;
        case 2:
            break;
        case 3:
            if (v->kind != 0) {
                v->kind = 1;
            }
            break;
        }
    }
    /* (unsigned char): lbu (0x2CE2B8, 0x2CE2E4) */
    if ((unsigned char)p.free[0] & 0x80) {
        v->flags |= 4;
    }
    /* Retail shifts the flags as a 64-bit value (dsrl, 0x2CE304), as main's flag tests do. The
     * local that holds it is our guess. */
    sys = D_007474A0.flags5E4;
    if (((sys >> SYSFLAG_SOFT_EVENT_BIT) & 1) == 1) {
        v->flags |= 8;
    }
    v->key0 = key0;
    v->key1 = key1;
    /* (unsigned char): retail loads free[0] with lbu (0x2CE324) */
    v->stateFlags = flags | (unsigned char)p.free[0] | (p.unk24[0] << 8);
    v->optFlags = p.unk24[1] | (p.unk24[2] << 8);
    v->delay = delay;
    if (v->optFlags & 6) {
        v->optFlags |= 1;
    }
    v->handle = SdeSndIdNew();
    cSndSeVoice_Link(v);
    return v->handle;
}
