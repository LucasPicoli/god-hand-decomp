/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"
#include "godhand/criStm.h"

/* SfdInitPrm.decSvr; MoviePool_init and mwsflib_InitLibWork's default pass 0. */
typedef enum SfdDecSvr {
    SFD_DEC_SVR_IDLE = 0
} SfdDecSvr;

/* Sofdec init parameters: copied whole into a local before use. Names are ours. */
typedef struct SfdInitPrm {
    float vhz;                  /* 0x00 vsync rate, 59.94 by default */
    int f04;                    /* 0x04 */
    int latency;                /* 0x08 lowered by 2 here, not below 0 */
    SfdDecSvr decSvr;           /* 0x0C enum: typed int, 3 instructions differ (its load waits for the int stores) */
    int f10;
    int f14;
    int f18;
    int f1C;
} SfdInitPrm;

extern char D_00457B20[];
extern const char D_00457A80[];           /* "\nMWSFD/PS2EE Ver.3.65 Build:..." */
extern char D_00457B48[];
extern char D_00457B70[];
extern const char *volatile D_00758B00;   /* build banner pointer; as a plain pointer, 108 vs 109 words */

extern void MWSFSVM_Init(void);
extern void Forward346450_3462A8(void);
extern void StmMgr_start(void);
extern void SJRBF_Init(void);
extern void SJMEM_Init(void);
extern void SJUNI_Init(void);
extern int func_00349A30(void);
/* Declared in mwsfHn.h, which conflicts with mwsfd.h over MWSFSVM_Error. */
extern int MWSFLIB_SetErrCode(int err);
extern void mwsflib_InitLibWork(SfdInitPrm *prm);
extern int func_00345780(int v);
extern void mwsflib_SetDefCond(SfdInitPrm *prm);
extern void LSC_Init(void);
extern void Forward348BE0_3452C0(void);
extern void func_00335D18(void (*fn)(void), void *arg);
extern void MWSFSFX_Init(void);
extern void mwsflib_SetSvrFunc(SfdInitPrm *prm);

/* Initialize the Sofdec movie library subsystems on first call and increment the init count. */
__attribute__((section(".text.mwPlyInitSfdFx")))
void mwPlyInitSfdFx(SfdInitPrm *prm)
{
    SfdInitPrm loc;

    if (prm == 0) {
        MWSFSVM_Error(D_00457B20);
        return;
    }

    func_003A52F0(&loc, 0, sizeof(loc));
    loc.vhz = prm->vhz;
    loc.f04 = prm->f04;
    loc.latency = prm->latency;
    loc.decSvr = prm->decSvr;
    loc.f10 = prm->f10;
    loc.f14 = prm->f14;
    loc.f18 = prm->f18;
    loc.f1C = prm->f1C;
    D_00758B00 = D_00457A80;
    MWSFSVM_Init();
    Forward346450_3462A8();

    loc.latency -= 2;
    if (loc.latency < 0) {
        loc.latency = 0;
    }

    if (D_003EC7D8 == 0) {
        StmMgr_start();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (func_00349A30() != 0) {
            MWSFLIB_SetErrCode(-0x65);
            MWSFSVM_Error(D_00457B48);
        }
        mwsflib_InitLibWork(&loc);
        D_003EE09C = 0;
        if (func_00345780((int)(loc.vhz * 1000.0f + 0.5f)) != 0) {
            MWSFSVM_Error(D_00457B70);
        }
        D_003EC7DC = 1;
        mwsflib_SetDefCond(&loc);
        LSC_Init();
        func_00335D18(Forward348BE0_3452C0, 0);
        MWSFSFX_Init();
        mwsflib_SetSvrFunc(&loc);
    }

    D_003EC7D8++;
}
