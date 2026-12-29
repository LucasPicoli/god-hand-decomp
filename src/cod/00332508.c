/* cygnus-2.96 matched TU. */

/* DTX: the CRI EE-to-IOP data-transfer client. */

#include "godhand/sif.h"

extern int D_003D84BC;              /* dtx_init_cnt */
extern unsigned int D_003D84A4;     /* the DTX RPC server id */
extern sceSifClientData D_003D8D40; /* dtx_clnt */
extern char D_00454270[];           /* "DTX_Init: sceSifBindRpc failed" style message */
extern void ADXPS2_PrintfErr(char *msg);

/* Bind the DTX RPC client on the first call, spinning until the IOP server
 * answers; count every call. A failed bind reports and hangs. */
__attribute__((section(".text.DTX_Init")))
void DTX_Init(void)
{
    int i;
    int end;                        /* the delay loop runs i down to this; a local, so the -1 is set before i */

    if (D_003D84BC == 0) {
        for (;;) {
            if (sceSifBindRpc(&D_003D8D40, D_003D84A4, 0) < 0) {
                ADXPS2_PrintfErr(D_00454270);
                for (;;) ;
            }
            if (D_003D8D40.server != 0) break;
            end = -1;
            for (i = 0xFFFF; i != end; i -= 4) ;
        }
    }
    D_003D84BC++;
}
