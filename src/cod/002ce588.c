/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndEntry.h"
#include "godhand/cOmBase.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

struct HitHost;
extern int cSndSeVoice_ckHitSet(struct HitHost *self, float *pos);
extern unsigned int D_00747A84;         /* system state word */
extern int func_00308DA8(void *ignore, cVec *from, cVec *to);

/* Fills the driver parameters of a voice that starts playing: the fixed
 * volume and pitch of a global voice, the listener volume and pan of a placed
 * one, then the start scales, and builds the driver node. Returns 0 when the
 * sound is hidden or the driver refuses a value, else 1. */
__attribute__((section(".text.cSndSeVoice_Play")))
int cSndSeVoice_Play(cSndSeVoice *v, SndEntryParam *e)
{
    short dist;
    short pan;
    cVec from;
    cVec to;

    if (v->kind == 0) {
        if (v->idA >= 0) {
            e->volL = e->volR = v->idA;
        }
        if (v->idB >= 0) {
            e->pitch = v->idB;
        }
    }
    if (v->stateFlags & 0x100) {
        if (func_00308DA8(D_00747B20, copyVecArg(&from, v->pos),
                          copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            return 0;
        }
    }
    if ((v->stateFlags & 1) && !(D_00747A84 & 0x8000000)) {
        if (cSndSeVoice_ckHitSet((struct HitHost *)sndSys(), v->pos) == 1) {
            e->unk0C |= 1;
            if (e->unk28 != 0xFFFF) {
                e->unk28++;
            }
        }
    }
    if (v->kind != 0) {
        int vol;
        int par;

        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, &pan);
        vol = UpdateEntryVolume_3751B8(e, dist);
        par = UpdateEntryParams_3752A0(e, pan);
        if (vol == -1 || par == -1) {
            return 0;
        }
    }
    if ((D_00747A84 & 0x8000000) && v->obj != 0) {
        e->volL = (int)(e->volL * sndSys()->f68);
        e->volR = (int)(e->volR * sndSys()->f68);
        if (e->volL > 0x80) {
            e->volL = 0x80;
        }
        if (e->volR > 0x80) {
            e->volR = 0x80;
        }
        v->stateFlags |= 0x80000;
    }
    if (v->stateFlags & 2) {
        e->volL = (int)(e->volL * sndSys()->f60);
        e->volR = (int)(e->volR * sndSys()->f60);
        if (e->volL > 0x80) {
            e->volL = 0x80;
        }
        if (e->volR > 0x80) {
            e->volR = 0x80;
        }
    }
    if (v->stateFlags & 0x200) {
        if (func_00308DA8(D_00747B20, copyVecArg(&from, v->pos),
                          copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            e->volL = (int)(e->volL * 0.3f);
            e->volR = (int)(e->volR * 0.3f);
        }
    }
    if (D_00747A2C.unk00 >= 0) {
        if (v->obj != 0 && ((cOmBase *)v->obj)->speedRate < 1.0f && (v->optFlags & 1)) {
            v->stateFlags |= 0x10000;
        }
        if (v->stateFlags & 0x10000) {
            e->unk1C -= 0xF00;
            if (v->optFlags & 2) {
                e->volL = (int)(e->volL * 1.4f);
                e->volR = (int)(e->volR * 1.4f);
                if (e->volL > 0x80) {
                    e->volL = 0x80;
                }
                if (e->volR > 0x80) {
                    e->volR = 0x80;
                }
            }
            if (v->optFlags & 4) {
                e->volL = 0;
                e->volR = 0;
            }
        }
    }
    v->curVolL = e->volL;
    v->curVolR = e->volR;
    v->curPitch = e->pitch;
    v->curPan = e->pan;
    BuildSoundNode_374DF8(e, v->handle);
    return 1;
}
