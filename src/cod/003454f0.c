/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

/* Clear the work area and the server flag, take the frame timing from prm (59.94 fps, 1, 1,
 * decSvr 0 without one) and set active. Retail holds the timing's address (0x345530). */
__attribute__((section(".text.mwsflib_InitLibWork")))
void mwsflib_InitLibWork(MwsfsvrTiming *prm)
{
    MwsfsvrWork *work = GetD003EC7E0_3452B0();
    MwsfsvrTiming *time;

    func_003A52F0(work, 0, MWSFSVR_WORK_SIZE);
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->unk5C = 0;
    time = &work->time;
    if (prm != 0) {
        time->fps = prm->fps;
        time->num = prm->num;
        time->latency = prm->latency;
        time->decSvr = prm->decSvr;
    } else {
        time->fps = MWSFSVR_DEF_FPS;
        time->num = 1;
        time->latency = 1;
        time->decSvr = SFD_DEC_SVR_IDLE;
    }
    work->unk3C = 0;
    work->active = 1;
    work->flg = 0;
}
