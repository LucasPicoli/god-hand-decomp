/* cygnus-2.96 matched TU. */
/* The ADXT server step: adxt_ExecHndl (0x32CFF8) and the steps of four handle states
 * (0x32C5F8..0x32CE94). The PLAYEND step and the two end checks keep their own files.
 *
 * recvx-decomp and 3s-decomp have these functions together in one file, adx_tsvr.c, and retail has
 * them side by side. Retail's adxt_ExecHndl also shows that the compiler had seen the four bodies:
 * with any one of them only declared, the branch before its call turns into bnel (0x32D030,
 * 0x32D048, 0x32D060, 0x32D078). The locals and the names of the steps agree with those two
 * projects (github.com/AshfordFamily/recvx-decomp, github.com/crowded-street/3s-decomp), where
 * AdxSjd_stepFill is adxt_stat_prep. */
#include "godhand/adxPly.h"
#include "godhand/adxmThread.h"    /* D_003C7418 */
#include "godhand/criAix.h"         /* SJ_SplitChunk */
#include "godhand/criStm.h"         /* memset (func_003A52F0) */
#include "godhand/globals.h"
#include "godhand/ps2rna.h"

#define ADXT_MAX_FILL       0x2000  /* AdxSjd_stepFill waits for no more samples (0x32CA54) */
#define ADXT_OBUF_EMPTY     0x40    /* an output joint with fewer bytes has played out (0x32CC50) */

/* An end sector no stream reaches, so the end callback never runs (0x32C878). */
#define ADXSTM_EOS_NONE     0x7FFFFFFF

/* ADXT_STAT_DECINFO: clears sub. A file or AFS handle with a start pending first opens its stream,
 * returning while the stream is busy. Once the decoder has read the header: more channels than the
 * handle was made for are reported and the handle stopped; otherwise it sets the decode size, the
 * loop or end trap, the output's format, volume and pan, calls D_003D145C if set and goes to
 * ADXT_STAT_PREP. A decoder error gives ADXT_STAT_ERROR. */
__attribute__((section(".text.adxt_stat_decinfo")))
void adxt_stat_decinfo(AdxPly *adxt)
{
    Sint8 errbuf[32];   /* whole is at sp+0x20 in retail; the call below is passed 16 */
    int whole = 0;
    int rest = 0;
    int sctsize = ADXSTM_SECTOR_SIZE;   /* retail divides by a register (div, 0x32C7D0) */
    AdxSjd *sjd = adxt->sjd;
    int stat;
    int nch;
    int sfreq;
    int nloop;
    int blk;
    int nsmpl;
    int bps;

    adxt->sub = 0;
    if ((adxt->pmode == ADXT_PMODE_FNAME || adxt->pmode == ADXT_PMODE_AFS) && adxt->startReq == 1) {
        if (func_00328098(adxt->stm) == ADXSTM_STAT_BUSY) {
            return;
        }
        if (adxt->sjo != 0) {
            adxt->sjo->vt->reset(adxt->sjo);
        }
        adxt_start_stm(adxt, adxt->fname, adxt->dir, adxt->fileOfst, adxt->fileNsct);
        adxt->startReq = 0;
    }

    stat = Obj3260_GetByte_1_D778(sjd);
    if (stat == ADXSJD_STAT_DECODE) {
        nch = Obj3270_GetVia4_0033CE98_77A0(sjd);
        if (adxt->maxnch < nch) {
            ADXERR_ItoA2(nch, adxt->maxnch, errbuf, 16);
            /* cast: ADXERR_ItoA2 writes Sint8 text */
            func_0033F1A8(D_004528C0, (const char *)errbuf);
            ADXT_Stop(adxt);
            return;
        }
        sfreq = Obj3270_GetVia4_Obj33C8_14_7788(sjd);
        nloop = GetVia4_Obj33C8_GetShort_24_327800(sjd);
        /* three server calls' samples for a looping stream, one and a half for any other */
        if (nloop > 0) {
            adxt->flush = sfreq / adxt->svrfreq * 3;
        } else {
            adxt->flush = sfreq / adxt->svrfreq * 3 / 2;
        }
        blk = Obj3270_GetVia4_Obj33C8_10_77D0(sjd) * 2;
        adxt->flush = (adxt->flush + blk) / blk * blk;
        StoreArgAndUpdateChildB(sjd, adxt->flush);
        if (nloop > 0) {
            if (adxt->pmode == ADXT_PMODE_MEM) {
                adxt->lpRest = 0;
            } else {
                int lpEnd = GetVia4_Obj33C8_GetField_34_7878_327878(sjd);

                /* retail stores it twice (0x32C7E4, 0x32C7F8) */
                adxt->lpRest = sctsize - lpEnd % sctsize;
                adxt->lpRest %= sctsize;
                adxt->lpEndSct = (lpEnd + sctsize - 1) / sctsize;
                ADXSTM_SetEos(adxt->stm, adxt->lpEndSct);
                /* cast: adxt_eos_entry takes the handle as char * */
                ADXSTM_EntryEosFunc(adxt->stm, (void (*)(void *))adxt_eos_entry, adxt);
            }
            GetVia4_Obj33C8_GetField_30_7860_327860(sjd);
            adxt->trapSmpl = GetVia4_Obj33C8_GetField_28_7818_327818(sjd);
            Obj3270_SetField_3C(sjd, adxt->trapSmpl);
            Obj3270_SetField_44(sjd, 0);
            Obj3270_SetField_40(sjd, 0);
            Obj3270_SetField_48_4C(sjd, adxt_trap_entry_lps, adxt);
        } else {
            if (adxt->stm != 0) {
                ADXSTM_SetEos(adxt->stm, ADXSTM_EOS_NONE);
            }
            Obj3270_SetField_3C(sjd, Obj3270_GetVia4_Obj33C8_18_77E8(sjd));
            Obj3270_SetField_44(sjd, 0);
            Obj3270_SetField_40(sjd, 0);
            /* cast: criSj.h types the callback void (*)(char *) */
            Obj3270_SetField_48_4C(sjd, (void (*)(char *))adxt_nlp_trap_entry, adxt);
        }
        sfreq = Obj3270_GetVia4_Obj33C8_14_7788(sjd);
        nch = Obj3270_GetVia4_0033CE98_77A0(sjd);
        nsmpl = Obj3270_GetVia4_Obj33C8_18_77E8(sjd);
        bps = Obj3270_GetVia4_0033CEF0_77B8(sjd);
        Obj3260_Tramp_00338848_D428(adxt->rna, bps);
        Obj3260_Tramp_00338710_D3C8(adxt->rna, sfreq);
        Obj3260_Tramp_003386E0_D3B0(adxt->rna, nch);
        Obj3260_NoOp_D490(adxt->rna, nsmpl);
        ADXT_SetOutVol(adxt, adxt->outvol);
        func_0032B490(adxt, &whole, &rest);
        if (whole != 0 || rest != 0) {
            func_0032B488(adxt, whole, rest);
        }
        adxt_set_outpan(adxt);
        if (adxt->amp != 0) {
            func_0033C238(adxt->amp, sfreq);
        }
        if (Obj3270_GetVia4_Obj33C8_98_7770(sjd) == 2) {
            Obj3260_CallReturn0_003388F8_D498(adxt->rna, func_00327968(sjd));
        }
        Obj3260_Tramp_003382A0_D320(adxt->rna, 1);
        if (D_003D145C != 0) {
            D_003D145C(adxt, sfreq, nch, nsmpl);
        }
        adxt->stat = ADXT_STAT_PREP;
    } else if (stat == ADXSJD_STAT_ERROR) {
        adxt->stat = ADXT_STAT_ERROR;
    }
}

/* ADXT_STAT_PREP: ready once the output holds enough samples, has room for no more than one block,
 * or the decoder has finished. A ready handle that isn't busy goes to ADXT_STAT_PLAYING, starting
 * the output and its clock unless paused; unk71 is set even when busy. With the decoder finished,
 * silence is written into each output joint.
 * The last decoder test reads adxt->sjd again, as retail does. */
__attribute__((section(".text.AdxSjd_stepFill")))
void AdxSjd_stepFill(AdxPly *adxt)
{
    SjChunk ck;
    SjObj *sj;
    void *rna = adxt->rna;
    AdxSjd *sjd = adxt->sjd;
    int have = Obj3260_Tramp_003383B0_D358(rna);
    int room = ADXRNA_GetNumRoom(rna);
    int lim = adxt->flush;
    int nch;
    int bytes;
    int i;

    if (lim > ADXT_MAX_FILL)
        lim = ADXT_MAX_FILL;
    if (have >= lim || Obj3270_GetVia4_Obj33C8_10_77D0(sjd) >= room
        || Obj3260_GetByte_1_D778(adxt->sjd) == ADXSJD_STAT_END) {
        if (adxt->busy == 0) {
            if (adxt->pause == 0) {
                Obj3260_Tramp_00338338_D338(rna, 1);
                adxt->baseCount = 0;
                adxt->baseVsync = D_003C7418;
            }
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->unk71 = 1;
    }
    if (Obj3260_GetByte_1_D778(adxt->sjd) != ADXSJD_STAT_END)
        return;
    nch = func_0032A5B8(adxt);
    bytes = adxt->flush * nch * 2;
    for (i = 0; i < nch; i++) {
        sj = adxt->sjiA[i];
        sj->vt->getChunk(sj, 0, bytes, &ck);
        func_003A52F0(ck.data, 0, ck.len);
        sj->vt->putChunk(sj, 1, &ck);
    }
}

/* ADXT_STAT_PLAYING: once a handle that no longer loops has reached lpPos (if set), turns the
 * decoder's trap off. Once the decoder has finished and every output joint is nearly empty, goes to
 * ADXT_STAT_DECEND. */
__attribute__((section(".text.adxt_stat_playing")))
void adxt_stat_playing(AdxPly *adxt)
{
    int i;
    int nch;

    if (adxt->lpflg == 0 && adxt->lpPos != 0 && Obj3270_GetField_30(adxt->sjd) >= adxt->lpPos)
        Obj3270_SetField_3C(adxt->sjd, -1);
    if (Obj3260_GetByte_1_D778(adxt->sjd) != ADXSJD_STAT_END)
        return;
    nch = Obj3270_GetVia4_0033CE98_77A0(adxt->sjd);
    D_003D1460 = nch;
    for (i = 0; i < nch; i++) {
        SjObj *sj = adxt->sjiA[i];

        D_003D1464 = sj->vt->getNumData(sj, 1);
        if (D_003D1464 >= ADXT_OBUF_EMPTY)
            break;
    }
    if (i == nch)
        adxt->stat = ADXT_STAT_DECEND;
}

/* ADXT_STAT_DECEND: feeds the same number of silent samples (flush, or the least any joint has room
 * for) to every output joint and adds it to sub. Once all the samples before the silence have
 * played, stops the output and goes to ADXT_STAT_PLAYEND. */
__attribute__((section(".text.adxt_stat_decend")))
void adxt_stat_decend(AdxPly *adxt)
{
    SjChunk ck[ADXPLY_CH_MAX];
    SjChunk tail[ADXPLY_CH_MAX];
    int nch;
    int i;
    int len;
    int max;
    int n;

    D_003D1468 = Obj3260_Tramp_003383B0_D358(adxt->rna);
    nch = Obj3270_GetVia4_0033CE98_77A0(adxt->sjd);
    Forward33B658_33E678();
    len = adxt->flush;
    for (i = 0; i < nch; i++) {
        adxt->sjiA[i]->vt->getChunk(adxt->sjiA[i], 0, len * sizeof(short), &ck[i]);
        /* bytes to 16-bit samples; retail divides unsigned (srl, 0x32CD28), as sizeof makes it */
        if (ck[i].len / sizeof(short) < len)
            len = ck[i].len / sizeof(short);
    }
    for (i = 0; i < nch; i++) {
        SJ_SplitChunk(&ck[i], len * sizeof(short), &ck[i], &tail[i]);
        func_003A52F0(ck[i].data, 0, ck[i].len);
        adxt->sjiA[i]->vt->putChunk(adxt->sjiA[i], 1, &ck[i]);
        adxt->sjiA[i]->vt->ungetChunk(adxt->sjiA[i], 0, &tail[i]);
    }
    adxt->sub += len;
    Forward33B670_33E690();
    max = 0;
    for (i = 0; i < nch; i++) {
        n = adxt->sjiA[i]->vt->getNumData(adxt->sjiA[i], 1) / sizeof(short);
        if (n >= max)
            max = n;
    }
    if (max + Obj3260_Tramp_003383B0_D358(adxt->rna) - adxt->sub <= 0) {
        Obj3260_Tramp_003382A0_D320(adxt->rna, 0);
        Obj3260_Tramp_00338338_D338(adxt->rna, 0);
        PS2RNA_SetDiscardSw(adxt->rna, 1);
        adxt->stat = ADXT_STAT_PLAYEND;
    }
}

/* One server step of a handle: a null one is reported; otherwise runs the step of its state (none
 * for the other states), then the end-of-data and read-error checks. */
__attribute__((section(".text.adxt_ExecHndl")))
void adxt_ExecHndl(AdxPly *adxt)
{
    if (adxt == 0) {
        func_0033F130(D_00452918);
        return;
    }
    if (adxt->stat == ADXT_STAT_PLAYING)
        adxt_stat_playing(adxt);
    else if (adxt->stat == ADXT_STAT_DECINFO)
        adxt_stat_decinfo(adxt);
    else if (adxt->stat == ADXT_STAT_PREP)
        AdxSjd_stepFill(adxt);
    else if (adxt->stat == ADXT_STAT_DECEND)
        adxt_stat_decend(adxt);
    else if (adxt->stat == ADXT_STAT_PLAYEND)
        func_0032CE98(adxt);
    ADXT_ExecRdCompChk(adxt);
    ADXT_ExecRdErrChk(adxt);
}
