/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

__attribute__((section(".text.func_003B2028")))
void func_003B2028(void *pkt, void *data)
{
    SifSregPkt *p = pkt;
    SifCmdData *cmd = data;

    cmd->sregs[p->reg] = p->val;
}

__attribute__((section(".text.func_003B2B70")))
void func_003B2B70(sceSifRpcPkt *pkt){ pkt->pid = 0; pkt->rec &= ~1u; }

__attribute__((section(".text.func_003B6688")))
int func_003B6688(int *a0, int *a1, unsigned int a2){
  unsigned int n = a2 >> 2, i = 0;
  while (i < n) { *a0 = *a1; a1++; a0++; i++; }
  return 0;
}

__attribute__((section(".text.func_003B6870")))
int func_003B6870(int *a0, int *a1, unsigned int a2){
  unsigned int n = a2 >> 2, i = 0;
  while (i < n) { *a0 = *a1; a1++; a0++; i++; }
  return 0;
}

__attribute__((section(".text.func_003B7AE8")))
int func_003B7AE8(int *a0, int *a1, unsigned int a2){
  unsigned int n = a2 >> 2, i = 0;
  while (i < n) { *a0 = *a1; a1++; a0++; i++; }
  return 0;
}
