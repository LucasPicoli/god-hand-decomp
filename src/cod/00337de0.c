/* cygnus-2.96 matched TU. */
#include "godhand/criStm.h"
#include "godhand/globals.h"

typedef struct RnaSjVtbl {
    void *pad[9];
    int (*getNumData)(void *sj, int id);    /* 0x24 */
} RnaSjVtbl;

typedef struct RnaSj {
    RnaSjVtbl *vt;
} RnaSj;

typedef struct RnaObj {
    signed char used;                       /* 0x00 */
    char pad01[3];
    int nch;                                /* 0x04 */
    StmEnt *ent[2];                         /* 0x08 */
    void *dtr[2];                           /* 0x10 */
    RnaSj *sj[2];                           /* 0x18 */
    int urpcId;                             /* 0x20 */
    int f24;                                /* 0x24 */
    int f28;                                /* 0x28 */
    int f2C;                                /* 0x2C */
    int pad30;                              /* 0x30 */
    int pad34;                              /* 0x34 */
    int f38;                                /* 0x38 */
    int f3C;                                /* 0x3C */
    int f40[2];                             /* 0x40 */
    int f48[2];                             /* 0x48 */
    signed char f50;                        /* 0x50 */
    signed char f51;                        /* 0x51 */
    signed char f52;                        /* 0x52 */
    signed char f53;                        /* 0x53 */
    signed char f54;                        /* 0x54 */
    signed char f55;                        /* 0x55 */
    unsigned char f56;                      /* 0x56 */
    unsigned char f57;                      /* 0x57 */
    signed char f58;                        /* 0x58 */
    signed char f59;                        /* 0x59 */
    signed char f5A;                        /* 0x5A */
    signed char f5B;                        /* 0x5B */
    int f5C;                                /* 0x5C */
    int f60;                                /* 0x60 */
} RnaObj;

extern RnaObj D_003E2B68[16];
extern char D_00455678[];
extern char D_004556A0[];
extern char D_004556C8[];

extern StmEnt *CriStm_allocEntry(void);
extern void func_00337398(void *a0);
extern int DTX_CallUrpc(int cmd, int *in, int nin, int *out, int nout);
extern void *DTR_Create(RnaSj *sj, StmObj *obj, StmEnt *ent);
extern void DTR_Destroy(void *dtr);

/* Allocates and initializes a PS2RNA channel handle, binding per-channel stream
 * entries, URPC voice ID, and DTR transfer handles, rolling back on failure.
 * The rollback sends URPC command 9 for urpcId once per channel, as retail does. */
__attribute__((section(".text.func_00337DE0")))
RnaObj *func_00337DE0(RnaSj **sj, int nch)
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
    rna->nch = nch;

    for (i = 0; i < nch; i++) {
        rna->ent[i] = CriStm_allocEntry();
        if (rna->ent[i] == 0) {
            func_003260C8(D_00455678);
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
        rna->f56 = 1;
        rna->f57 = 1;
    } else {
        arg[1] = D_003E0750;
        rna->f56 = (unsigned char)D_003E0750;
        rna->f57 = (unsigned char)D_003E0750;
    }

    for (i = 0; i < nch; i++) {
        arg[2 + i] = (int)rna->ent[i]->f4;
    }

    rna->urpcId = DTX_CallUrpc(8, arg, 4, retbuf, 1);
    if (rna->urpcId == 0) {
        func_003260C8(D_004556A0);
        return 0;
    }

    for (i = 0; i < nch; i++) {
        rna->dtr[i] = DTR_Create(sj[i], rna->ent[i]->obj, rna->ent[i]);
        if (rna->dtr[i] == 0) {
            func_003260C8(D_004556C8);
            for (k = 0; k < nch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }
                if (rna->urpcId != 0) {
                    arg[0] = rna->urpcId;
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

    rna->f50 = 0;
    rna->f51 = 0;
    rna->f52 = nch;
    rna->f53 = nch;
    rna->f38 = 0;
    rna->f3C = 0;
    rna->f54 = 0;
    rna->f55 = 0;
    rna->f5B = 0;
    rna->f5A = 0;

    for (i = 0; i < nch; i++) {
        rna->f40[i] = 0;
        rna->f48[i] = 0;
    }

    rna->f58 = 0;
    rna->f59 = 1;
    rna->f5C = 0;
    rna->f60 = 0;
    rna->f24 = 0;
    rna->f28 = sj[0]->vt->getNumData(sj[0], 1) + sj[0]->vt->getNumData(sj[0], 0);
    rna->f2C = 0x4000;
    rna->used = 1;
    return rna;
}
