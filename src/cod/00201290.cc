/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDvd.h"

/* Job i of a job array. The helper is our guess; retail reads the states through further copies of
 * &job[0] (s5 at 0x2012B8, t5 and t4 at 0x201414) and everything else from self. With
 * self->job[i].state written out, 284 for 289 instructions. */
static __inline__ cDvdJob *cDvdJob_at(cDvdJob *job, int i)
{
    return &job[i];
}

/* Pack the queued jobs to the front, sort them by arg6C, highest first, and start the first. */
__attribute__((section(".text.func_00201290")))
void func_00201290(cDvd *self)
{
    cDvdJob tmp;
    cDvdJob *best;
    int i, j;

    for (i = 0; i < CDVD_JOB_NUM; i++) {
        if (cDvdJob_at(self->job, i)->state == 0) {
            for (j = i + 1; j < CDVD_JOB_NUM; j++) {
                if (cDvdJob_at(self->job, j)->state != 0) {
                    self->job[i] = self->job[j];
                    func_00201228(self, &self->job[j]);
                    break;
                }
            }
            if (j == CDVD_JOB_NUM) break;
        }
    }
    for (i = 0; i < CDVD_JOB_NUM - 1 && cDvdJob_at(self->job, i)->state != 0; i++) {
        best = &self->job[i];
        for (j = i + 1; j < CDVD_JOB_NUM; j++) {
            if (cDvdJob_at(self->job, j)->state != 0
                && best->arg6C < self->job[j].arg6C)
                best = &self->job[j];
        }
        if (&self->job[i] != best) {
            tmp = self->job[i];
            self->job[i] = *best;
            *best = tmp;
        }
    }
    if (cDvdJob_at(self->job, 0)->state != 0) {
        self->cur = &self->job[0];
        cDvd_startJobHeap(self, &self->job[0]);
        self->queueNum = 2;
    } else {
        self->queueNum = 0;
    }
}

} /* extern "C" */
