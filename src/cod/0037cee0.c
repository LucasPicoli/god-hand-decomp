/* sn-2.95.3-136 matched TU. */
#include "godhand/sceDma.h"
#include "godhand/seqNode.h"


/* sn-2.95.3-136 */


__attribute__((section(".text.SdeVmngOpenNml")))
SeqLink *SdeVmngOpenNml(SndSeParam *p)
{
    SeqLink *link = &D_0076C8C0[p->chNo];

    if (link->flags != 0) {
        return 0;
    }
    return link;
}

__attribute__((section(".text.func_0037D060")))
SeqLink *func_0037D060(int owner)
{
    int i;
    SeqLink *p = D_0076C8C0;

    for (i = 0; i < SEQ_NUM; i++) {
        if (p->flags != 0 && p->owner == owner)
            return p;
        p++;
    }
    return 0;
}

__attribute__((section(".text.func_0037D100")))
SeqLink *func_0037D100(unsigned short bank)
{
    int i;
    SeqLink *p = D_0076C8C0;

    for (i = 0; i < SEQ_NUM; i++) {
        if (p->flags != 0 && p->bank == bank)
            return p;
        p++;
    }
    return 0;
}

/* sn-2.95.3-136 */


__attribute__((section(".text.vregOpenDirect")))
SeqNode *vregOpenDirect(signed char i)
{
    SeqNode *n = &D_0076CF20[i];

    if (n->flags != 0) {
        return 0;
    }
    return n;
}

__attribute__((section(".text.SdeVregOutPchCalc")))
void SdeVregOutPchCalc(SeqNode *n) {
    int s;
    int t;

    s = n->rndPch + n->dopPch;
    n->unk4A = s;
    if ((n->kind & 1) == 0) {
        t = n->plDopPch;
        n->unk4A = s + t;
    }
}

/* sn-2.95.3-136 */
__attribute__((section(".text.CheckAddress")))
unsigned int CheckAddress(unsigned int addr)
{
    if ((addr >> 28) == 7) {
        addr &= 0xFFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}

__attribute__((section(".text.init__3iosP9streambufP7ostream")))
void init__3iosP9streambufP7ostream(char *t,int sb,int tie){if(sb==0)t[0x1A]=4;else t[0x1A]=0;*(int*)(t+0)=sb;*(int*)(t+4)=tie;*(short*)(t+0x18)=0x20;*(long*)(t+0x10)=0x11;*(int*)(t+0x1C)=6;t[0x1B]=0;*(int*)(t+8)=0;*(int*)(t+0x20)=0;}
