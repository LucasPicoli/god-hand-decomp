/* include/godhand/eeKernelFn.h - EE kernel calls more than one unit makes.
 *
 * eeKernel.h holds the rest. Older units declare these themselves with their own
 * types, so the prototypes live here for the units that take them from a
 * header.
 */
#ifndef GODHAND_EEKERNELFN_H
#define GODHAND_EEKERNELFN_H

#include "godhand/eeKernel.h"

/* scePrintf: print to the debug console with interrupts disabled. */
void func_003B1F28(const char *fmt, ...);

/* Over the 64-byte lines from start to end: SyncDCache writes the data cache back and invalidates
 * it, func_003B0640 only invalidates it. */
void SyncDCache(void *start, void *end);
void func_003B0640(void *start, void *end);

/* Host file seek with a 64-bit position; retail's text (0x4540D0) calls it sceLseek64. */
long func_003B56A0(int fd, long pos, int whence);

#endif /* GODHAND_EEKERNELFN_H */
