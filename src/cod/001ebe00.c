/* sn-2.95.3-136 matched TU. */

#include "godhand/DogRace.h"

extern void cModel_calcParts(void *m);

static inline void SetBit(int *w, int b) {
    if ((unsigned int)b < 0x20) {
        *w |= (int)(1L << b);
    }
}

static inline void ClrBit(int *w, int b) {
    if ((unsigned int)b < 0x20) {
        *w &= ~(int)(1L << b);
    }
}

__attribute__((section(".text.func_001EBE00")))
void func_001EBE00(DogRace *self, unsigned short idx, int flag) {
    int b1, b2, e;
    char *tbl;
    void **q;
    void **q2;
    void *m;

    if ((unsigned int)idx < 5) {
        e = idx * 2 + 1;
        b1 = idx + 1;
        b2 = idx + 6;
        if (flag != 0) {
            ClrBit(&self->unk54, b1);
            SetBit(&self->unk54, b2);
        } else {
            tbl = (char *)self->scroll; /* the table is stepped in bytes */
            q = (void **)(tbl + idx * 8);
            m = *q;
            if (m != 0) {
                q2 = (void **)(tbl + e * 4);
                if (*q2 != 0) {
                    *(float *)((char *)m + 0x104) = 1.5707964f;
                    *(float *)((char *)*q2 + 0x104) = -1.5707964f;
                    cModel_calcParts(*q);
                    cModel_calcParts(*q2);
                    SetBit(&self->unk54, b1);
                    ClrBit(&self->unk54, b2);
                }
            }
        }
    }
}
