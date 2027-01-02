/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cNode.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"

/* Scale the object's rotation by its param record's damping factor, add the drift step per axis, wrap each angle, then store the rotation back. */
__attribute__((section(".text.cGameObj_dampAndWrapRotation")))
void cGameObj_dampAndWrapRotation(char *s)
{
    float v[4];
    float w[4];
    float *q;
    char *p;

    /* the casts: this body keeps the node and its vectors as bytes and floats */
    func_002B62F8((cVec *)v, (cNode *)s);
    p = *(char **)(s + 0x100);
    *(float *)(s + 0x128) = *(float *)(s + 0x128) * *(float *)(p + 0x1C0);
    *(float *)(s + 0x12C) = *(float *)(s + 0x12C) * *(float *)(p + 0x1C0);
    *(float *)(s + 0x130) = *(float *)(s + 0x130) * *(float *)(p + 0x1C0);
    *(float *)(s + 0x128) = Adjust_theta(*(float *)(s + 0x128) + *(float *)(p + 0x1C4) * 0.001f);
    p = *(char **)(s + 0x100);
    *(float *)(s + 0x12C) = Adjust_theta(*(float *)(s + 0x12C) + *(float *)(p + 0x1C8) * 0.001f);
    p = *(char **)(s + 0x100);
    *(float *)(s + 0x130) = Adjust_theta(*(float *)(s + 0x130) + *(float *)(p + 0x1CC) * 0.001f);
    q = w;
    w[0] = *(float *)(s + 0x128);
    w[1] = *(float *)(s + 0x12C);
    w[2] = *(float *)(s + 0x130);
    q[3] = 1.0f;
    capVu0AddVectorXYZ(v, v, q);
    Adjust_theta_vec(v);
    /* casts: s is the node and v its vector, both held as raw pointers here */
    func_002B6230((cNode *)s, (cVec *)v);
}
