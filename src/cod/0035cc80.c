/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criFs.h"
#include "godhand/newlibStdio.h"
#include "godhand/sftim.h"
#include "godhand/sftrnHn.h"

/* Adds a line with the handle's stamps, counters and errors to the debug log sftst_DebInit sets
 * up: D_003EE320 is its buffer (0 for no log: nothing is done), D_003EE31C the buffer's size,
 * D_003EE328 where the next line goes and D_003EE32C where the lines start. With 0x400 bytes or
 * less left, the next line goes there again. */
__attribute__((section(".text.sftst_DebWrite")))
void sftst_DebWrite(SftrnHn *hn)
{
    char buf[0x100];
    int n;

    if (D_003EE320 == 0)
        return;
    /* (long): the format's numbers are all 64-bit (%ld, %lX). Without the casts, 116 instructions
     * for 118. */
    n = func_003A6C58(buf, D_00459AA8, hn,
                      hn->ref.time / hn->ref.unit,
                      (long)UTY_MulDiv(1000, hn->ref.time, hn->ref.unit),
                      hn->ref.time >> 32, hn->ref.time, hn->ref.time & 0x7FFFFFFF,
                      hn->unk188, hn->in.time,
                      hn->out.time, hn->in.time - hn->out.time, hn->unk188 - hn->out.time,
                      (long)hn->unk190[7], (long)hn->unk190[8],
                      (long)hn->unk190[9], (long)hn->unk1B8,
                      (long)hn->unk04, (long)hn->unk08,
                      (long)hn->unk190[3], (long)hn->unk190[4],
                      (long)hn->unk190[0], (long)hn->unk190[1], (long)hn->unk190[2],
                      (long)hn->unk190[5], (long)hn->unk190[6],
                      (long)D_003EE0A4);
    func_003A57C4(D_003EE328, buf);
    D_003EE328 += n;
    if (D_003EE328 >= D_003EE320 + D_003EE31C - 0x400)
        D_003EE328 = D_003EE32C;
}
