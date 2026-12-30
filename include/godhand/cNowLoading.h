/* include/godhand/cNowLoading.h - the now-loading screen task. */
#ifndef GODHAND_CNOWLOADING_H
#define GODHAND_CNOWLOADING_H

/* The object retail passes to cNowLoading_executeTask (0x2A6838-0x2A683C). */
extern void *D_003C2558;

/* Start the now-loading task once; self is not read. */
void cNowLoading_executeTask(void *self);
/* End the now-loading task; self is not read. */
void cNowLoading_exitTask(void *self);

#endif
