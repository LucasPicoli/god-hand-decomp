/* sn-2.95.3-136 matched TU. */
/* 0x002D8A10, 588 bytes, world light: loads one preset's settings into the world light and packs
 * the live lights to the front. */
#include "godhand/cWorldLight.h"
#include "godhand/gameWork.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"

/* Moves every light that is neither free nor without an id to the front of the array and returns
 * how many there are. tmp's three vectors start zeroed (0x2D8B5C sqc2 $vf0). Ours. */
static __inline__ int packLights(cWorldLight *w)
{
    int n = 0;
    int i;
    cWorldLightRec tmp;
    /* Held for the registers: retail loads 0xFF twice, for the compare and for the store (0x2D8B78,
     * 0x2D8B7C). With the macro in the compare the function is 144 for 147 instructions; as an
     * unsigned short, state's own type, 8 words differ. */
    unsigned char freeState = WORLDLIGHT_LIGHT_FREE;

    VU0_SQC2_VF0_MEM(tmp.v10, 0);
    VU0_SQC2_VF0_MEM(tmp.v20, 0);
    VU0_SQC2_VF0_MEM(tmp.v30, 0);
    for (i = 0; i < w->lightNum; i++) {
        if (w->light[i].state != freeState && w->light[i].id != 0) {
            tmp = w->light[i];
            w->light[i].state = WORLDLIGHT_LIGHT_FREE;
            w->light[n] = tmp;
            n++;
        }
    }
    return n;
}

/* Loads the preset's settings into the world light; its third vector (v50) is not loaded. Ours. */
static __inline__ void applySettings(cWorldLight *w, cWorldLightPreset *p)
{
    vec3_copy(w->v30, p->v30);
    vec3_copy(w->ambient, p->ambient);
    /* four 4-byte copies (0x2D8A98 to 0x2D8AD4); as w->head = p->head: 139 for 147 instructions */
    w->head.w[0] = p->head.w[0];
    w->head.w[1] = p->head.w[1];
    w->head.w[2] = p->head.w[2];
    w->head.w[3] = p->head.w[3];
    w->f10[0] = p->f10[0];
    w->f10[1] = p->f10[1];
    w->f10[2] = p->f10[2];
    w->f10[3] = p->f10[3];
    w->f10[4] = p->f10[4];
    w->f10[5] = p->f10[5];
    w->b60 = p->b60;
    w->f64 = p->f64;
    w->f68 = p->f68;
    w->b6C = p->b6C;
    w->f70 = p->f70;
    w->f74 = p->f74;
}

/* Makes preset slot the current one: stores slot in self, loads the preset's settings and, when it
 * has a light array, packs the live lights. Returns the preset; 0 when it is null, or when it has a
 * light array and an event runs. */
__attribute__((section(".text.cWorldLight_loadPreset")))
cWorldLightPreset *cWorldLight_loadPreset(cWorldLight *self, int slot)
{
    /* The one world light object; self gets only unk16288. Declared before preset: the other way
     * round 4 words differ. With D_00604700 written at both calls instead, 11 words differ. */
    cWorldLight *w = &D_00604700;
    /* from the symbol: as &w->preset[slot], 94 words differ */
    cWorldLightPreset *preset = &D_00604700.preset[slot];

    if (preset == 0) {
        return 0;
    }
    self->unk16288 = slot;
    applySettings(w, preset);
    if (preset->lights == 0) {
        return preset;
    }
    /* the count is not stored: retail has no write of lightNum here */
    packLights(w);
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING) {
        return 0;
    }
    return preset;
}
