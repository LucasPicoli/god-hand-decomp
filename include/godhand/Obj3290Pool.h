/* include/godhand/Obj3290Pool.h - the lock of the ADX stream pool (CRI libadxe).
 *
 * The pool is D_003D04D0 (ADXStm.h). D_003D04C4 is the lock word the
 * trampoline Obj3290_Tramp_0033BF18_9058 takes.
 */
#ifndef GODHAND_OBJ3290POOL_H
#define GODHAND_OBJ3290POOL_H

#include "godhand/ADXStm.h"

extern volatile int D_003D04C4;         /* lock word, polled by other threads */
extern int Obj3290_Tramp_0033BF18_9058(volatile int *lock);
extern void func_003288E0(ADXStm *stm);

/* The CRI lock pair around the stream pool: svm_lock(1) and svm_unlock(1). */
extern void Obj3290_Tramp_0033E678_9028(void);
extern void Obj3290_Tramp_0033E690_9040(void);

#endif
