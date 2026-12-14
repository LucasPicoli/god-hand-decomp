/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"

extern int D_00747A80;
extern int cGameObj_isClip();
extern int cModel_isClip();

__attribute__((section(".text.func_00279F00")))
int func_00279F00(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}

/* clone */

__attribute__((section(".text.func_0027A2B8")))
int func_0027A2B8(int a0) {
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) {
        return 1;
    }
    return cModel_isClip(a0) != 0;
}

/* clone */

__attribute__((section(".text.func_0027ADA8")))
int func_0027ADA8(int a0) {
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) {
        return 1;
    }
    return cModel_isClip(a0) != 0;
}

__attribute__((section(".text.func_0027D0E8")))
int func_0027D0E8(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}

__attribute__((section(".text.func_0027E5D0")))
int func_0027E5D0(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}

__attribute__((section(".text.func_00280AF8")))
int func_00280AF8(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}

__attribute__((section(".text.func_00282E58")))
int func_00282E58(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}

/* clone */

__attribute__((section(".text.func_00283620")))
int func_00283620(int a0) {
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) {
        return 1;
    }
    return cModel_isClip(a0) != 0;
}

/* clone */

__attribute__((section(".text.func_00284000")))
int func_00284000(int a0) {
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) {
        return 1;
    }
    return cModel_isClip(a0) != 0;
}

__attribute__((section(".text.func_00288D40")))
int func_00288D40(void *a0) {
    char *s0 = (char *)&D_00747A80;
    int v;
    if (D_00747A80 & FLAGS5E0_ENEMY_CLIP) return 1;
    if (cGameObj_isClip(a0) != 0) return 1;
    v = *(int *)(s0 - 0x54) & 0x400000;
    return v != 0;
}
