/* sn-2.95.3-136: linear search for *val in [first, last), unrolled by four. */

#include "godhand/ptrVec.h"

__attribute__((section(".text.func_00312DB8")))
void **func_00312DB8(void **first, void **last, void **val, void *tag) {
    int trip;

    for (trip = (last - first) >> 2; trip > 0; trip--) {
        if (*first == *val) return first;
        first++;
        if (*first == *val) return first;
        first++;
        if (*first == *val) return first;
        first++;
        if (*first == *val) return first;
        first++;
    }
    switch (last - first) {
    case 3:
        if (*first == *val) return first;
        first++;
    case 2:
        if (*first == *val) return first;
        first++;
    case 1:
        if (*first == *val) return first;
        first++;
    case 0:
    default:
        return last;
    }
}

