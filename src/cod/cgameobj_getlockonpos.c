/* sn-2.95.3-136 matched TU. */
#include "godhand/cGameObj.h"

/* The object's lock-on position, through its method table. The method takes the object, offset by
 * lockOnDelta. */
__attribute__((section(".text.cGameObj_getLockOnPos")))
cVec *cGameObj_getLockOnPos(cGameObj *self)
{
    return cGameObj_vt(self)->lockOn((char *)self + cGameObj_vt(self)->lockOnDelta);
}
