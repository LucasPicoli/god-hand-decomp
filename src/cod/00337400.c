/* cygnus-2.96 matched TU. */
/* ps2rna_sndcbf, the PS2RNA send callback (registered by PS2RNA_Init). */
#include "godhand/ps2rna.h"

/* Fills buf with a command for each changed setting of the handles whose used byte
 * is 1 and marks the setting as sent. The play switch is sent only for 1 to 0,
 * before the other settings but the discard switch, and for 0 to 1, after all of
 * them. The walk stops at 128 commands, or at 127 before the pan commands. The
 * output balance command follows the pan commands untested, so two pan changes
 * from 126 and a balance change write cmd[128]; the later == 128 tests then no
 * longer stop the walk, as in retail. arg is not read. */
__attribute__((section(".text.ps2rna_sndcbf")))
void ps2rna_sndcbf(int arg, Ps2RnaCmdBuf *buf)
{
    RnaObj *rna;
    int n;
    int i;
    int ch;
    Ps2RnaCmd *cmd;

    n = 0;
    /* Retail keeps buf + 0x10 in a register from the start (0x337410). */
    cmd = buf->cmd;
    i = 0;
    /* 3s-decomp's ps2_rna.c has a for loop left by goto; this is the same loop without one. */
    do {
        rna = &D_003E2B68[i];
        if (rna->used == 1) {
            if (n == 128)
                break;
            if (rna->discardsw != rna->discardswSent) {
                cmd[n].cmd = 8;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->discardsw;
                n++;
                rna->discardswSent = rna->discardsw;
            }
            if (n == 128)
                break;
            if (rna->playsw == 0 && rna->playswSent == 1) {
                cmd[n].cmd = 2;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->playsw;
                n++;
                rna->playswSent = rna->playsw;
            }
            if (n == 128)
                break;
            if (rna->stmType != rna->stmTypeSent) {
                cmd[n].cmd = 10;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->stmType;
                n++;
                rna->stmTypeSent = rna->stmType;
            }
            if (n == 128)
                break;
            if (rna->spu2Core != rna->spu2CoreSent) {
                cmd[n].cmd = 12;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->spu2Core;
                n++;
                rna->spu2CoreSent = rna->spu2Core;
            }
            if (n == 128)
                break;
            if (rna->nch != rna->nchSent) {
                cmd[n].cmd = 3;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->nch;
                n++;
                rna->nchSent = rna->nch;
            }
            if (n == 128)
                break;
            if (rna->sfreq != rna->sfreqSent) {
                cmd[n].cmd = 4;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->sfreq;
                n++;
                rna->sfreqSent = rna->sfreq;
            }
            if (n == 128)
                break;
            if (rna->outvol != rna->outvolSent) {
                cmd[n].cmd = 5;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg2 = D_003DF768[-rna->outvol];
                cmd[n].arg1 = 0;
                n++;
                rna->outvolSent = rna->outvol;
            }
            if (n == 128)
                break;
            /* Retail compares with 128 and then 127, as 3s-decomp's version does. */
            if (n == 127)
                break;
            for (ch = 0; ch < rna->nch; ch++) {
                if (rna->outpan[ch] != rna->outpanSent[ch]) {
                    cmd[n].cmd = 9;
                    cmd[n].ioprna = rna->ioprna;
                    cmd[n].arg1 = ch;
                    cmd[n].arg2 = rna->outpan[ch];
                    n++;
                    rna->outpanSent[ch] = rna->outpan[ch];
                }
            }
            if (rna->outBalance != rna->outBalanceSent) {
                cmd[n].cmd = 13;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->outBalance;
                n++;
                rna->outBalanceSent = rna->outBalance;
            }
            if (n == 128)
                break;
            if (rna->playsw == 1 && rna->playswSent == 0) {
                cmd[n].cmd = 2;
                cmd[n].ioprna = rna->ioprna;
                cmd[n].arg1 = rna->playsw;
                n++;
                rna->playswSent = rna->playsw;
            }
            if (n == 128)
                break;
        }
        i++;
    } while (i < 16);
    buf->ncmd = n;
}
