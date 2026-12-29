#include "godhand/SndEntry.h"

__attribute__((section(".text.SdeSsqFadeSet")))
void SdeSsqFadeSet(int target, short a, short b)
{
    if (target == 0)
        ForwardSoundEventAll_375DE0(a, b);
    else
        BuildSoundEventEntry_375E78(target, a, b);
}
