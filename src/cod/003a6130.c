/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibStdio.h"

/* newlib libc/stdio -- transcribed. */

__attribute__((section(".text.fileno_3A6130")))
int fileno_3A6130(FILE *f)
{
  CHECK_INIT (f);
  return f->_file;
}
