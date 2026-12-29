/* cygnus-2.96 matched TU. */
/* Two steps of the CRI AIX player (AIXP). They share this file because func_0032E770 calls
 * aixp_set_reload_time_sub (0x32DD70), and retail's code for the caller shows that the compiler had
 * seen the callee's body: with a prototype alone, 13 words of func_0032E770 differ (of 282). No
 * public AIXP source has turned up, so the shape of func_0032E770's C is ours. */
#include "godhand/criAix.h"
#include "godhand/globals.h"
#include "godhand/mwPlyOpen.h"     /* the lock and error trampolines */


/* Pass the stream its two sizes: the second is unk118, the first is the byte rate times the
 * reload time, or half of unk118 when no reload time is set.
 * != first: with the == arm first, 32 for 33 instructions. */
__attribute__((section(".text.aixp_set_reload_time_sub")))
void aixp_set_reload_time_sub(AixpHn *hn)
{
    if (hn->unk1E4 != 0.0f) {
        /* casts: the byte rate times the reload time, back to whole bytes */
        int v = (int)((float)AIXP_GetByteRate(hn) * hn->unk1E4);

        func_00328C80(hn->stm, v, hn->unk118);
    } else {
        func_00328C80(hn->stm, hn->unk118 / 2, hn->unk118);
    }
}

/* The player's server step; a null handle is reported. In PREP it pauses the tracks. Until unk1AC
 * is set and while unk1E0 is below 2, it starts the stream when unk1B2 asks and func_00328098 is
 * not 2, then, in demultiplexer state 2, sets up by func_0032F570's value: 0 loads phrase unk1C0
 * (PLAYEND and return when out of range), 1 reads to the end and links the first track's handle
 * (ERROR without one). With unk1E0 2 or more, state 0 resets the track joints and starts the
 * demultiplexer, state 2 starts the tracks. Once unk1AC is set, value 0 goes to PLAYING when the
 * tracks play and value 1 at once. In PLAYING it goes to PLAYEND, for value 0, when the
 * demultiplexer state is 3 and aixp_is_track_playend returns 1; for value 1, when func_00328098
 * is not 2 and the first handle's state is 5 or 0. Last, a stream error gives ERROR. */
__attribute__((section(".text.func_0032E770")))
void func_0032E770(AixpHn *hn)
{
    /* Retail reads it before the null test (0x32E798). */
    AixDmx *dmx = hn->dmx;
    /* Retail keeps hn + 0xC from before the null test (0x32E780) and uses it once (0x32E984). */
    AdxPly **adxt = hn->adxt;
    int i;
    int phno;
    int ofs;
    int len;

    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452E90);
        return;
    }
    if (hn->stat == AIXP_STAT_PREP) {
        aixp_pause_track(hn, 1);
        if (hn->unk1AC == 0) {
            if (hn->unk1E0 < 2) {
                int st = func_00328098(hn->stm);

                Obj33F8_Tramp_0033B658_FC70();
                if (hn->unk1B2 == 1 && st != ADXSTM_STAT_BUSY) {
                    hn->unk1B2 = 0;
                    Obj33F8_Tramp_0033B670_FC88();
                    aixp_start_stm(hn);
                } else {
                    Obj33F8_Tramp_0033B670_FC88();
                }
                if (func_0032F468(dmx) == 2) {
                    func_0032F4C8(dmx);
                    switch (func_0032F570(dmx)) {
                    case 0:
                        phno = hn->unk1C0;
                        hn->unk1BC = phno;
                        /* hn->dmx, not dmx: retail reloads it (0x32E878). */
                        if (phno < 0 || phno >= func_0032F4F0(hn->dmx)) {
                            hn->stat = AIXP_STAT_PLAYEND;
                            return;
                        }
                        AIXSJD_GetPhMediaInf(dmx, phno, &ofs, &len);
                        func_003280D8(hn->stm, ofs / ADXSTM_SECTOR_SIZE);
                        ADXSTM_SetEos(hn->stm, (ofs + len) / ADXSTM_SECTOR_SIZE);
                        func_0032F4B8(dmx, 0);
                        if (hn->unk1B0 == 1 || hn->unk1B1 == 1)
                            func_0032F4C0(dmx, 1);
                        aixp_set_track_lnk_sw(hn, 1);
                        aixp_start_track(hn);
                        break;
                    case 1:
                        ADXSTM_SetEos(hn->stm, -1);
                        func_0032F4B8(dmx, 0);
                        if (hn->unk1B0 == 1 || hn->unk1B1 == 1)
                            func_0032F4C0(dmx, 1);
                        if (hn->adxt[0] != 0) {
                            ADXT_SetLnkSw(hn->adxt[0], 1);
                            func_00329D38(adxt[0], hn->trkSj[0]);
                        } else {
                            Obj33F8_Tramp_0033F130_FCB0(D_00452EB8);
                            hn->stat = AIXP_STAT_ERROR;
                        }
                        break;
                    }
                    hn->unk1AC = 1;
                }
            } else {
                int st = func_0032F468(dmx);

                if (st == 0) {
                    for (i = 0; i < hn->ntrk; i++)
                        hn->trkSj[i]->vt->reset(hn->trkSj[i]);
                    if (hn->unk1B0 == 1 || hn->unk1B1 == 1)
                        func_0032F4C0(dmx, 1);
                    AIXSJD_Start(dmx);
                } else if (st == 2) {
                    aixp_start_track(hn);
                    hn->unk1AC = 1;
                }
            }
        } else {
            switch (func_0032F570(dmx)) {
            case 0:
             
                if (aixp_is_track_playing(hn) == 1) {
                    Obj33F8_Tramp_0033B658_FC70();
                    if (hn->unk1A8 == 0)
                        aixp_pause_track(hn, 0);
                    aixp_set_reload_time_sub(hn);
                    hn->stat = AIXP_STAT_PLAYING;
                    hn->unk1AC = 0;
                    Obj33F8_Tramp_0033B670_FC88();
                }
                break;
            case 1:
                hn->stat = AIXP_STAT_PLAYING;
                break;
            }
        }
    }
    if (hn->stat == AIXP_STAT_PLAYING) {
        switch (func_0032F570(dmx)) {
        case 0:
            if (func_0032F468(dmx) == 3) {
                if (aixp_is_track_playend(hn) == 1)
                    hn->stat = AIXP_STAT_PLAYEND;
            }
            break;
        case 1:
            if (func_00328098(hn->stm) != ADXSTM_STAT_BUSY) {
                int st = GuardedCall_00329FD0_329F98(hn->adxt[0]);

                if (st == ADXT_STAT_PLAYEND || st == 0)
                    hn->stat = AIXP_STAT_PLAYEND;
            }
            break;
        }
    }
    Obj33F8_Tramp_0033B658_FC70();
    if (hn->stm != 0) {
        if (func_00328098(hn->stm) == ADXSTM_STAT_ERR)
            hn->stat = AIXP_STAT_ERROR;
    }
    Obj33F8_Tramp_0033B670_FC88();
}
