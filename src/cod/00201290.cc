/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDvd.h"

/* Job i of the queue. A helper with a local, not self->job at each state test: retail reads
 * the states through a second copy of &job[0] (0x2012B8). With self->job[i].state written out,
 * 284 for 289 instructions; with the helper returning &self->job[i], 281. */
static __inline__ cDvdJob *cDvd_jobAt(cDvd *self, int i)
{
    cDvdJob *job = self->job;

    return job + i;
}

/* Pack the queued jobs to the front, sort them by arg6C, highest first, and start the first. */
__attribute__((section(".text.func_00201290")))
void func_00201290(cDvd *self)
{
    cDvdJob tmp;
    cDvdJob *best;
    int i, j;

    for (i = 0; i < CDVD_JOB_NUM; i++) {
        if (cDvd_jobAt(self, i)->state == 0) {
            for (j = i + 1; j < CDVD_JOB_NUM; j++) {
                if (cDvd_jobAt(self, j)->state != 0) {
                    self->job[i] = self->job[j];
                    func_00201228(self, &self->job[j]);
                    break;
                }
            }
            if (j == CDVD_JOB_NUM) break;
        }
    }
    for (i = 0; i < CDVD_JOB_NUM - 1 && cDvd_jobAt(self, i)->state != 0; i++) {
        best = &self->job[i];
        for (j = i + 1; j < CDVD_JOB_NUM; j++) {
            if (cDvd_jobAt(self, j)->state != 0
                && best->arg6C < self->job[j].arg6C)
                best = &self->job[j];
        }
        if (&self->job[i] != best) {
            tmp = self->job[i];
            self->job[i] = *best;
            *best = tmp;
        }
    }
    if (cDvd_jobAt(self, 0)->state != 0) {
        self->cur = &self->job[0];
        cDvd_startJobHeap(self, &self->job[0]);
        self->queueNum = 2;
    } else {
        self->queueNum = 0;
    }
}

} /* extern "C" */
