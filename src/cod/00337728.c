/* cygnus-2.96 matched TU. */
#include "godhand/criStm.h"
#include "godhand/globals.h"
#include "godhand/IopXfer.h"

extern const char *volatile D_003DF760;    /* "PS2RNA Ver.1.35 Build:..." banner pointer */
extern int D_003E0720;
extern int D_003E0728;
extern int D_003E072C;
extern int D_003E0758;
extern int D_003E0760;
extern int D_003E31AC;
extern char D_003E31B0[0x8D0];

extern char D_004555B8[];
extern char D_00455600[];
extern char D_00455628[];

extern void SJRMT_Init(void);
extern void SJX_Init(void);
extern void DTX_Init(void);
extern void func_00337A00(void);
extern void ps2rna_init_psj(void);
extern int sceSifAllocIopHeap(int size);
extern void func_00332378(IopXfer *x, void *cb, int a2);
extern void func_00332388(IopXfer *x, void *cb, int a2);
extern void ps2rna_rcvcbf(int a, int *p);
extern void ps2rna_sndcbf(void);
extern int DTX_CallUrpc(int cmd, int *in, int nin, int *out, int nout);

/* Initializes the PS2RNA sound-stream subsystem on first call, allocating the
 * IOP transfer buffers and registering the URPC channel, then bumps the refcount. */
__attribute__((section(".text.PS2RNA_Init")))
void PS2RNA_Init(void)
{
    int arg[4];

    (void)D_003DF760;   /* retail reads the banner pointer and drops it (lw at 0x337764) */
    if (D_003E0710 == 1 && D_003E0708 <= 0) {
        return;
    }

    if (D_003E0754 == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        func_00337A00();
        ps2rna_init_psj();

        func_003A52F0(D_003E31B0, 0, 0x8D0);
        D_003E31AC = 0x880;
        D_003E0758 = ((int)D_003E31B0 + 0x40) & -0x40;

        if (D_003E075C == 0) {
            D_003E075C = sceSifAllocIopHeap(0x8D0);
            if (D_003E075C == 0) {
                ADXPS2_PrintfErr(D_004555B8, 0x8D0);
                for (;;)
                    ;
            }
        }
        ADXPS2_PrintfErr(D_00455480, 0x8D0, D_003E075C);

        D_003E0760 = (D_003E075C + 0x40) & -0x40;
        /* (char *): the buffer's address is kept in an int global */
        D_003E31A8 = func_00332178(1, (char *)D_003E0758, D_003E0760, D_003E31AC);
        if (D_003E31A8 == 0) {
            ADXPS2_PrintfErr(D_00455600);
            for (;;)
                ;
        }
        func_00332378(D_003E31A8, ps2rna_rcvcbf, 0);
        func_00332388(D_003E31A8, ps2rna_sndcbf, 0);

        if (D_003E0724 == 0) {
            D_003E072C = D_003E0708;
            D_003E0720 = (D_003E0708 << 10) + 0x40;
            D_003E0724 = sceSifAllocIopHeap(D_003E0720);
            if (D_003E0724 == 0) {
                ADXPS2_PrintfErr(D_00455628, D_003E0720);
                for (;;)
                    ;
            }
            ADXPS2_PrintfErr(D_00455480, D_003E0720, D_003E0724);
        }

        D_003E0728 = (D_003E0724 + 0x3F) & -0x40;
        arg[0] = D_003E072C;
        arg[1] = D_003E0728;
        arg[2] = D_003E0720;
        DTX_CallUrpc(10, arg, 3, 0, 0);
    }

    D_003E0754++;
}
