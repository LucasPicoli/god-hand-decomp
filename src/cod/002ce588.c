/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndEntry.h"
#include "godhand/cOmBase.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

extern unsigned int D_00747A84;         /* system state word */
extern int func_00308DA8(void *ignore, cVec *from, cVec *to);

/* Fills the driver parameters of a voice that starts playing: the fixed
 * volume and pitch of a global voice, the listener volume and pan of a placed
 * one, then the start scales, and builds the driver node. Returns 0 when the
 * sound is hidden or the driver refuses a value, else 1. */
__attribute__((section(".text.cSndSeVoice_Play")))
int cSndSeVoice_Play(cSndSeVoice *v, SndSeParam *e)
{
    short dist;
    short pan;
    cVec from;
    cVec to;

    if (v->kind == 0) {
        if (v->idA >= 0) {
            e->steVol = e->srdVol = v->idA;
        }
        if (v->idB >= 0) {
            e->stePan = v->idB;
        }
    }
    if (v->stateFlags & 0x100) {
        if (func_00308DA8(D_00747B20, copyVecArg(&from, v->pos),
                          copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            return 0;
        }
    }
    if ((v->stateFlags & 1) && !(D_00747A84 & SYSFLAG_SUBSCR_ON)) {
        if (cSndSeVoice_ckHitSet(sndSys(), v->pos) == 1) {
            e->efx |= 1;
            if (e->bankEnt != 0xFFFF) {
                e->bankEnt++;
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
    if ((D_00747A84 & SYSFLAG_SUBSCR_ON) && v->obj != 0) {
        e->steVol = (e->steVol * sndSys()->scale[2]);
        e->srdVol = (e->srdVol * sndSys()->scale[2]);
        if (e->steVol > 0x80) {
            e->steVol = 0x80;
        }
        if (e->srdVol > 0x80) {
            e->srdVol = 0x80;
        }
        v->stateFlags |= 0x80000;
    }
    if (v->stateFlags & 2) {
        e->steVol = (e->steVol * sndSys()->scale[0]);
        e->srdVol = (e->srdVol * sndSys()->scale[0]);
        if (e->steVol > 0x80) {
            e->steVol = 0x80;
        }
        if (e->srdVol > 0x80) {
            e->srdVol = 0x80;
        }
    }
    if (v->stateFlags & 0x200) {
        if (func_00308DA8(D_00747B20, copyVecArg(&from, v->pos),
                          copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            e->steVol = (e->steVol * 0.3f);
            e->srdVol = (e->srdVol * 0.3f);
        }
    }
    if (D_00747A2C.unk00 >= 0) {
        if (v->obj != 0 && ((cOmBase *)v->obj)->speedRate < 1.0f && (v->optFlags & 1)) {
            v->stateFlags |= 0x10000;
        }
        if (v->stateFlags & 0x10000) {
            e->dopPch -= 0xF00;
            if (v->optFlags & 2) {
                e->steVol = (e->steVol * 1.4f);
                e->srdVol = (e->srdVol * 1.4f);
                if (e->steVol > 0x80) {
                    e->steVol = 0x80;
                }
                if (e->srdVol > 0x80) {
                    e->srdVol = 0x80;
                }
            }
            if (v->optFlags & 4) {
                e->steVol = 0;
                e->srdVol = 0;
            }
        }
    }
    v->curVolL = e->steVol;
    v->curVolR = e->srdVol;
    v->curPitch = e->stePan;
    v->curPan = e->srdDir;
    BuildSoundNode_374DF8(e, v->handle);
    return 1;
}
