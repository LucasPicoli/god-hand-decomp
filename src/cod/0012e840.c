/* sn-2.95.3-136 matched TU. */

#include "godhand/vu0.h"
#include "godhand/cOmBase.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cCamManager.h"
#include "godhand/gameWork.h"

extern void *Getplayer(void);
extern int cCamManager_isCk_CamClass(void *mgr, int cls);
extern void func_001325A0(void *self, cVec *pos);

typedef struct VtEnt {
    short delta;
    short index;
    void (*pfn)(void *self, int a, int b);
} VtEnt;

/* The same slot read as a one-argument method. */
typedef struct VtEnt1 {
    short delta;
    short index;
    void (*pfn)(void *self);
} VtEnt1;

/* A body's method table; cCollisionScroll.h leaves it untyped. */
#define BODY_VT(n)  ((const VtEnt *)(n)->vt)
#define BODY_VT1(n) ((const VtEnt1 *)(n)->vt)

#define SYSFLAG_FOLLOW_CAM   0x8000000  /* GameSys.flags */
#define CAMCLASS_FOLLOW      0x10

/* Run method 3 of every body; when the follow flag is set, point self at the camera focus (or the
 * player) and run method 2 of every body. */
__attribute__((section(".text.ListOwner_updateFollowFocus")))
void ListOwner_updateFollowFocus(cCollisionScroll *self)
{
    cVec pos __attribute__((aligned(16)));
    cCollisionScrollSolid *n;
    void *pl;
    cVec *src;

    n = self->firstBody;
    while (n != 0) {
        BODY_VT1(n)[3].pfn((char *)n + BODY_VT(n)[3].delta);
        n = n->next;
    }
    if ((D_00747A2C.flags & SYSFLAG_FOLLOW_CAM) != 0) {
        pl = Getplayer();
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        pos.w = 1.0f;
        if (cCamManager_isCk_CamClass(&D_00463050, CAMCLASS_FOLLOW) != 0) {
            if (D_005CAFF0 != 0) {
                cVec_copy3(&pos, &D_005CAFF0->target);
            }
        } else if (pl != 0) {
            src = *(cVec **)((char *)pl + 0xF0);
            cVec_copy3(&pos, src);
        }
        func_001325A0(self, &pos);
        n = self->firstBody;
        while (n != 0) {
            BODY_VT(n)[2].pfn((char *)n + BODY_VT(n)[2].delta, 0, 0);
            n = n->next;
        }
    }
}
