/* sn-2.95.3-136 matched TU. */
/* SN C++: several helpers below take values by const reference; their comments give the cost. */
extern "C" {

#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cModelSetup.h"
#include "godhand/cWorldLight.h"
#include "godhand/drawQueue.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"

/* Every value by const reference: retail stores the fade-in clamp's 1.0 to 4($sp) (0x14A6BC) and
 * never reads it back; with clamp by value, 116 words differ. */
static __inline__ float fMax(const float &a, const float &b)
{
    return a < b ? b : a;
}

static __inline__ float fMin(const float &a, const float &b)
{
    return a < b ? a : b;
}

static __inline__ float fClamp(const float &a, const float &lo, const float &hi)
{
    return fMin(fMax(a, lo), hi);
}

static __inline__ int clampi(const int &a, const int &lo, const int &hi)
{
    int m = a < lo ? lo : a;

    return m < hi ? m : hi;
}

/* Whether the mesh data's num is 2 or more. Retail stores the pointer to 0($sp) and never reads it
 * back (0x14A7B4): it goes in by reference to const, which makes a temporary. num is read through a
 * reference so that the store stays before the read (0x14A7B8); with d->num in the return, 14 words
 * differ. */
static __inline__ int cMeshData_isMulti(const cMeshData *const &d)
{
    const unsigned short &num = d->num;

    return num >= 2;
}

/* 1 when a bit of mask is set in the word at 0xC. Retail loads the mask before the word (0x14A6FC,
 * 0x14A704) and keeps the 0/1 (0x14A70C), so the mask is a parameter and the result a byte;
 * 90 words differ when it returns int, 91 words differ with the test in place. */
static __inline__ unsigned char GameSys_testStage(const GameSys *sys, unsigned int mask)
{
    return (sys->stage & mask) != 0;
}

typedef int (*cModelTestFn)(void *self);
typedef void (*cModelStepFn)(void *self);
typedef void (*cModelDepthFn)(void *self, int depth, int pastLod);

/* Per-frame model update before drawing. A per-node model first takes its id from func_0031A6B0.
 * Returns when virtual method 6 says so; with texFlags bit 0x08000000 calls func_0014D828; then
 * calls virtual method 7, clears objFlags bit 0x200000 and returns when the model has no mesh.
 * Sets the depth (id + depthBias + 50), the distance fade (alphaB, unless node flag 0x2000) and
 * the fade-in (alphaC, with texFlags bit 0x40000000 and fadeIn above 0, unless node flag 0x2000).
 * With bit 0x100000 of D_00747A2C.stage set, alphaB is full and the depth at most 0x3FE.
 * Otherwise it returns for a depth under -50 (not for a 0x2000 node), holds the depth to
 * 1..0x3FE and, with no cutscene running, to life (returning there when alphaB is 0, not for a
 * 0x2000 node); alphaB is full in a cutscene. Then it calls mesh draw method 4, or 5 for data
 * with 2 or more in num (before 5 it returns for a model past ten times D_00604700.f10[1],
 * unless a 0x2000 node), and queues the model's extra packets for this frame's parity. */
__attribute__((section(".text.cModel_Trans")))
void cModel_Trans(cModel *self) {
    int parity = D_007474A0.frame & 1;
    cModelNode *node;
    cMeshData *data;
    int depth;
    int start;
    int pastLod;
    float target;
    float span;
    float t;
    float c;
    unsigned char i;
    char *pkt;
    unsigned int flags;
    short prio;

    if (self->drawKind == CMODEL_KIND_PER_NODE) {
        self->id = func_0031A6B0(D_00754C80, self->pos);
    }
    if (CVCALL_FN(self, 6, cModelTestFn)(CVCALL_THIS(self, 6)) != 0) {
        return;
    }
    if (self->texFlags & 0x08000000) {          /* lit through func_0014D828 */
        func_0014D828(self, &D_00604700);
    }
    depth = self->id + 50 + self->depthBias;
    CVCALL_FN(self, 7, cModelStepFn)(CVCALL_THIS(self, 7));
    self->objFlags &= ~0x200000;                /* this bit has no name in cModel.h */
    node = cModel_getMeshPtr(self, 0);
    if (node == 0) {
        return;
    }
    if (!(node->dispFlags & 0x2000)) {
        if (self->texFlags < 0) {
            start = self->life - self->fadeLen;
            if (start < depth) {
                /* with (unsigned char) on the value instead, 325 for 329 instructions */
                self->alphaB = fpu_truncNonNeg(
                    (1.0f - (float)(depth - start) / (float)self->fadeLen) * 255.0f);
            }
            if (self->life < depth) {
                self->alphaB = 0;
            }
            if (depth <= self->life - self->fadeLen) {
                self->alphaB = 0xFF;
            }
        } else {
            target = 255.0f;
            if (depth >= self->life) {
                target = 0.0f;
            }
            /* 1.0f - 0.8f: with 0.2f, 1 word differs. clampi: with two ?: statements on a
             * local, 331 for 329 instructions. */
            self->alphaB = clampi((int)(self->alphaB * 0.8f + target * (1.0f - 0.8f)), 0, 0xFF);
            if (self->alphaB < 5) {
                self->alphaB = 0;
            } else if (self->alphaB >= 0xFA) {
                self->alphaB = 0xFF;
            }
        }
    }
    pastLod = depth > self->lodDist;
    if (!(node->dispFlags & 0x2000) && (self->texFlags & 0x40000000) && 0.0f < self->fadeIn) {
        /* (float): the fraction of 10 the depth is at */
        t = (float)self->id / 10.0f;
        span = self->fadeIn < 2.0f ? self->fadeIn : 2.0f;
        t = (t - self->fadeIn) / span + 1.0f;
        c = fClamp(t, 0.0f, 1.0f);
        /* (int): alpha is a whole number */
        self->alphaC = (int)(c * c * c * 255.0f);
    }
    if (!GameSys_testStage(&D_00747A2C, 0x100000)) {
        if (!(node->dispFlags & 0x2000) && depth < -50) {
            return;
        }
        if (depth <= 0) {
            depth = 1;
        }
        if (self->life < depth && !(D_00747A2C.unk58 & SYSFLAG_EVENT_RUNNING)) {
            depth = self->life;
            if (!(node->dispFlags & 0x2000) && self->alphaB == 0) {
                return;
            }
        }
        if (depth > 0x3FE) {
            depth = 0x3FE;
        }
        /* the word read above as D_00747A2C.unk58, here at its own address (0x14A77C): spelled
         * as above, 331 for 329 instructions; with the test above spelled this way, 84 words
         * differ */
        if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING) {
            self->alphaB = 0xFF;
        }
    } else {
        self->alphaB = 0xFF;
        if (depth > 0x3FE) {
            depth = 0x3FE;
        }
    }
    data = node->data;
    if (!cMeshData_isMulti(data)) {
        CVCALL_FN(self, 4, cModelDepthFn)(CVCALL_THIS(self, 4), depth, pastLod);
    } else {
        /* (float): the depth is compared with a float distance */
        if (!(node->dispFlags & 0x2000) && D_00604700.f10[1] * 10.0f < (float)self->id) {
            return;
        }
        CVCALL_FN(self, 5, cModelDepthFn)(CVCALL_THIS(self, 5), depth, pastLod);
    }
    for (i = 2; i != 0; i--) {
        if (self->extraPacket[i - 1][parity] != 0) {
            /* flags, pkt and prio in locals: without flags 337, without pkt 331 for 329
             * instructions; with (short)depth at the call instead of prio, 8 words differ */
            flags = cModel_getMeshPtr(self, 0)->dispFlags;
            pkt = self->extraPacket[i - 1][parity];
            prio = depth;
            if (self->drawKind == CMODEL_KIND_PER_NODE) {
                if (flags & CMODEL_NODE_SORTED) {
                    func_0031A600(D_00754C80, 2, prio, pkt);
                } else {
                    func_0031A600(D_00754C80, 1, 0xD, pkt);
                }
            } else {
                func_0031A600(D_00754C80, self->drawKind, self->id, pkt);
            }
        }
    }
}
}
