/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndEntry.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/sceVu0.h"
#include "godhand/globals.h"

extern int func_00308DA8(void *ignore, cVec *from, cVec *to);

/* Turns the voice's state into driver parameters for this frame: follows its
 * object, sets volume and pan from the listener, applies the quiet and
 * occlusion scales, then eases the values towards the ones last sent and
 * queues the entry. Returns 0 when the driver refuses a value, else 1 (also
 * when nothing changed). */
__attribute__((section(".text.func_002CEA00")))
int func_002CEA00(cSndSeVoice *v, SndEntryParam *e)
{
    short dist;
    short pan;
    int d;

    if (v->obj != 0) {
        if (v->part == 0) {
            sceVu0CopyVector(v->pos, ((cOmBase *)v->obj)->pos);
        } else {
            sceVu0CopyVector(v->pos, ((cParts *)v->part)->pos);
        }
        v->pos[1] += 1.3f;
    }
    e->dirty = 0;
    switch (v->kind) {
    case 0:
        if (v->idA >= 0) {
            e->volL = e->volR = v->idA;
        }
        if (v->idB >= 0) {
            e->pitch = v->idB;
        }
        break;
    case 1:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, 0);
        if (UpdateEntryVolume_3751B8(e, dist) == -1) {
            return 0;
        }
        break;
    case 2:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, &pan);
        if (UpdateEntryVolume_3751B8(e, dist) == -1) {
            return 0;
        }
        if (UpdateEntryParams_3752A0(e, pan) == -1) {
            return 0;
        }
        v->flags |= 2;
        e->dirty = 0xF;
        break;
    case 3:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, 0, &pan);
        if (UpdateEntryVolume_3751B8(e, v->dist) == -1) {
            return 0;
        }
        if (UpdateEntryParams_3752A0(e, pan) == -1) {
            return 0;
        }
        v->flags |= 2;
        e->dirty = 0xF;
        break;
    }
    /* Retail reads stateFlags with optFlags as one doubleword here and at the
     * 0x600000000 test below (ld 0x18 at 0x2CEBA4, 0x2CECAC) and as words
     * elsewhere (lw 0x18, lw 0x1C), so both fields stay words. A word read
     * here: 4 words off; v->optFlags & 6 below: 404 words against 406, 9 off. */
    if ((*(unsigned long *)&v->stateFlags & 0x80004L) == 4) {
        e->volL = (int)(e->volL * sndSys()->f64);
        e->volR = (int)(e->volR * sndSys()->f64);
        e->dirty |= 0xB;
        v->flags |= 2;
    }
    if (v->stateFlags & 0x20) {
        e->volL = (int)(e->volL * sndSys()->f70);
        e->volR = (int)(e->volR * sndSys()->f70);
        e->dirty |= 0xB;
        v->flags |= 2;
    }
    if (v->stateFlags & 0x10000) {
        e->unk1C -= 0xF00;
        if (v->optFlags & 2) {
            e->volL = (int)(e->volL * 1.4f);
            e->volR = (int)(e->volR * 1.4f);
        }
        if (v->optFlags & 4) {
            e->volL = 0;
            v->curVolL = 0;
            e->volR = 0;
            v->curVolR = 0;
        }
        e->dirty |= 0xB;
        v->flags |= 2;
    } else if (*(unsigned long *)&v->stateFlags & 0x600000000L) {
        if (v->curVolL != e->volL || v->curVolR != e->volR) {
            e->dirty |= 0xB;
            v->flags |= 2;
        }
    }
    if (v->stateFlags & 0x200) {
        cVec from;
        cVec to;

        if (func_00308DA8(D_00747B20, copyVecArg(&from, v->pos),
                          copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            e->volL = (int)(e->volL * 0.3f);
            v->curVolL = e->volL;
            e->volR = (int)(e->volR * 0.3f);
            v->curVolR = e->volR;
            e->dirty |= 0xB;
            v->flags |= 2;
        } else if (v->curVolL != e->volL || v->curVolR != e->volR) {
            e->dirty |= 0xB;
            v->flags |= 2;
        }
    }
    if (!(v->flags & 2)) {
        return 1;
    }
    v->flags ^= 2;
    if (e->volL > 0x80) {
        e->volL = 0x80;
    }
    if (e->volR > 0x80) {
        e->volR = 0x80;
    }
    d = e->volL - v->curVolL;
    if ((d < 0 ? -d : d) >= 7) {
        e->volL = d < 0 ? v->curVolL - 6 : v->curVolL + 6;
    }
    v->curVolL = e->volL;
    d = e->volR - v->curVolR;
    if ((d < 0 ? -d : d) >= 7) {
        e->volR = d < 0 ? v->curVolR - 6 : v->curVolR + 6;
    }
    v->curVolR = e->volR;
    d = e->pitch - v->curPitch;
    if ((d < 0 ? -d : d) >= 4) {
        e->pitch = d >= 0 ? v->curPitch + 3 : v->curPitch - 3;
    }
    v->curPitch = e->pitch;
    while (e->pan - v->curPan >= 180) {
        e->pan -= 360;
    }
    while (e->pan - v->curPan < -179) {
        e->pan += 360;
    }
    {
        int panDiff = e->pan - v->curPan; /* its own local; reusing d is 4 words off */
        if ((panDiff < 0 ? -panDiff : panDiff) >= 13) {
            e->pan = panDiff < 0 ? v->curPan - 12 : v->curPan + 12;
        }
    }
    v->curPan = e->pan % 720;
    return AddSoundEntry_374F30(v->handle, e) != -1;
}
