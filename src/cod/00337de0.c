/* cygnus-2.96 matched TU. */
#include "godhand/ps2rna.h"
#include "godhand/globals.h"

extern char D_00455678[];
extern char D_004556A0[];
extern char D_004556C8[];

extern StmEnt *ps2rna_get_psj(void);
extern void func_00337398(void *a0);
extern int DTX_CallUrpc(int cmd, int *in, int nin, int *out, int nout);

/* Allocates and initializes a PS2RNA channel handle, binding per-channel stream
 * entries, URPC voice ID, and DTR transfer handles, rolling back on failure.
 * The rollback sends URPC command 9 for ioprna once per channel, as retail does. */
__attribute__((section(".text.func_00337DE0")))
RnaObj *func_00337DE0(SjObj **sj, int nch)
{
    int arg[4];
    int retbuf[4];
    int i;
    int j;
    int k;
    RnaObj *rna;

    for (i = 0; i < 16; i++) {
        rna = &D_003E2B68[i];
        if (rna->used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }

    if (D_003E0710 == 1 && D_003E0708 <= 0) {
        rna->used = 1;
        return rna;
    }

    func_003A52F0(rna, 0, sizeof(RnaObj));
    rna->maxnch = nch;

    for (i = 0; i < nch; i++) {
        rna->ent[i] = ps2rna_get_psj();
        if (rna->ent[i] == 0) {
            ADXPS2_PrintfErr(D_00455678);
            for (j = 0; j < nch; j++) {
                if (rna->ent[j] != 0) {
                    func_00337398(rna->ent[j]);
                }
            }
            return 0;
        }
    }

    arg[0] = nch;
    if (D_003E0750 == 2 || D_003E0738 == 1) {
        arg[1] = 1;
        rna->spu2Core = 1;
        rna->spu2CoreSent = 1;
    } else {
        arg[1] = D_003E0750;
        rna->spu2Core = D_003E0750;
        rna->spu2CoreSent = D_003E0750;
    }

    for (i = 0; i < nch; i++) {
        arg[2 + i] = (int)rna->ent[i]->f4;
    }

    /* cast: the URPC returns the IOP handle as an int */
    rna->ioprna = (void *)DTX_CallUrpc(8, arg, 4, retbuf, 1);
    if (rna->ioprna == 0) {
        ADXPS2_PrintfErr(D_004556A0);
        return 0;
    }

    for (i = 0; i < nch; i++) {
        /* (SjObj *): StmObj is criStm.h's own view of a stream joint. */
        rna->dtr[i] = DTR_Create(sj[i], (SjObj *)rna->ent[i]->obj);
        if (rna->dtr[i] == 0) {
            ADXPS2_PrintfErr(D_004556C8);
            for (k = 0; k < nch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }
                if (rna->ioprna != 0) {
                    arg[0] = (int)rna->ioprna;   /* cast: URPC arguments are ints */
                    DTX_CallUrpc(9, arg, 1, 0, 0);
                }
                if (rna->ent[k] != 0) {
                    func_00337398(rna->ent[k]);
                }
            }
            return 0;
        }
    }

    for (i = 0; i < nch; i++) {
        rna->sj[i] = sj[i];
    }

    rna->playsw = 0;
    rna->playswSent = 0;
    rna->nch = nch;
    rna->nchSent = nch;
    rna->outvol = 0;
    rna->outvolSent = 0;
    rna->stmType = 0;
    rna->stmTypeSent = 0;
    rna->discardsw = 0;
    rna->discardswSent = 0;

    for (i = 0; i < nch; i++) {
        rna->outpan[i] = 0;
        rna->outpanSent[i] = 0;
    }

    rna->unk58 = 0;
    rna->unk59 = 1;
    rna->outBalance = 0;
    rna->outBalanceSent = 0;
    rna->unk24 = 0;
    rna->unk28 = sj[0]->vt->getNumData(sj[0], 1) + sj[0]->vt->getNumData(sj[0], 0);
    rna->unk2C = 0x4000;
    rna->used = 1;
    return rna;
}
