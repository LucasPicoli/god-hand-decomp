#ifndef GODHAND_EMPHASETABLE_H
#define GODHAND_EMPHASETABLE_H

#include "godhand/cModel.h"

/* Enemy/gimmick phase table: one pointer-to-member handler per phase, indexed by the phase byte
 * (0x2F4 or 0x2F5 in the work). */
typedef struct EmPhaseTable { cPmf e[1]; } EmPhaseTable;

/* Run the handler of phase entry `no` of table `t` on `self`. It is a macro in a bare
 * block because an inline function and a do { } while (0) both move registers; this
 * form builds byte-identical to the open-coded body. `no` is evaluated twice, as retail
 * reads the phase byte twice. */
#define EM_PHASE_RUN(t, self, no)                                                   \
    {                                                                               \
        cPmf *e_;                                                                   \
        void (*fn_)(char *);                                                        \
        cVtEnt8 entry_;                                                             \
        int slot_;                                                                  \
        int index_;                                                                 \
        int adjust_;                                                                \
        int delta_;                                                                 \
                                                                                    \
        slot_ = (no) * sizeof(cPmf);                                                \
        e_ = (cPmf *)((char *)(t) + slot_);                                         \
        index_ = e_->index;                                                         \
        if (index_ >= 0) {                                                          \
            entry_ = (*(cVtEnt8 **)((char *)(self) + e_->u.delta2))[index_ - 1];    \
            fn_ = (void (*)(char *))entry_.pfn;                                     \
        } else {                                                                    \
            fn_ = *(void (**)(char *))((char *)(t) + slot_ + 4);                    \
        }                                                                           \
        adjust_ = (t)->e[(no)].delta;                                               \
        if (index_ >= 0) {                                                          \
            delta_ = entry_.delta + adjust_;                                        \
        } else {                                                                    \
            delta_ = adjust_;                                                       \
        }                                                                           \
        fn_((char *)(self) + delta_);                                               \
    }

extern EmPhaseTable D_003BD0B8;          /* the player's mode table */
extern EmPhaseTable D_003BDB18;
extern EmPhaseTable D_003BDC40;
extern EmPhaseTable D_003BDC80;
extern EmPhaseTable D_003BDCE0;
extern EmPhaseTable D_003BDE88;
extern EmPhaseTable D_003BF1C8;          /* the enemy's phase table */
extern EmPhaseTable D_003BFB00;
extern EmPhaseTable D_003BFE00;
extern EmPhaseTable D_003BFE98;
extern EmPhaseTable D_003BFF40;

#endif /* GODHAND_EMPHASETABLE_H */
