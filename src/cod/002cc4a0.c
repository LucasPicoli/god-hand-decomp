/* cygnus-2.96 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/sfmpvDec.h"

typedef struct {
  short f0;
  short f2;
  int f4;
} Obj_2CC4A0;

/* Marks a recent-call ring entry as empty. */
__attribute__((section(".text.cSndSeRecent_Clear")))
void cSndSeRecent_Clear(cSndSeRecent *r) {
  r->b = -1;
  r->a = -1;
  r->key = 0;
}

__attribute__((section(".text.SFMPVF_TermDec")))
void SFMPVF_TermDec(SftimHn *hn) {
  hn->mpv.work->f7C = 1;
}
