/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

typedef struct {
    int busy; /* 0x00 */
    int rate; /* 0x04 */
    int f8; /* 0x08 */
    int fC; /* 0x0C */
    int f10; /* 0x10 */
    int pad14;
    long time; /* 0x18 */
    long clock; /* 0x20 */
    int f28; /* 0x28 */
    int f2C; /* 0x2C */
} PlyInfo;
extern PlyInfo *sfmps_GetHd(SftimHn *hn);

__attribute__((section(".text.sfmps_SetMpsHd")))
void sfmps_SetMpsHd(SftimHn *hn)
{
    PlyInfo *inf = sfmps_GetHd(hn);
    SftimWork *tim = &hn->tim;
    SfdSjTbl *clk;
    SfdMvInf *mv;
    long now;

    if (inf != 0) {
        clk = (SfdSjTbl *)hn->ch.sjTbl;
        now = clk->now;
        if (now != 0x7FFFFFFFFFFFFFFFL) {
            mv = &hn->mv;
            tim->audioPts = now - inf->clock;
            if (inf->busy == 0) {
                inf->time = tim->clockBase;
                inf->rate = mv->f18 * 50;
                inf->clock = clk->clock;
                inf->f8 = mv->f1C;
                inf->fC = clk->f04;
                inf->f10 = clk->f08;
                inf->f28 = clk->firstVch;
                inf->f2C = clk->f30;
            }
        }
    }
}
