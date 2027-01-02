#include "godhand/rand.h"

__attribute__((section(".text.func_0031D168")))
float func_0031D168(float minimum, float maximum, unsigned int *seed)
{
    float half;
    float random;
    half = (maximum - minimum) * 0.5f;
    random = func_0031D108(seed);
    minimum = minimum + half;
    half = half * random;
    return half + minimum;
}
