/* sn-2.95.3-136 matched TU. */
/* C++ for the colour class with constructors and the helpers that take a reference or return by
 * value. Plain C gives 546 for 514 instructions. */
extern "C" {

#include "godhand/espNodeFn.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"

/* func_002FC1A0's own colour class: with FxTrailColor and a maker function, 538 for 514
 * instructions. The class and the helpers are our guess. */
struct Rgba : FxTrailColor {
    Rgba(const FxTrailColor &c) : FxTrailColor(c) {}
    Rgba(float r_, float g_, float b_, float a_) { r = r_; g = g_; b = b_; a = a_; }
};

/* The colour c times k, and a plus b. */
static inline Rgba Rgba_scale(Rgba c, float k)
{
    c.r *= k;
    c.g *= k;
    c.b *= k;
    c.a *= k;
    return c;
}

static inline Rgba Rgba_add(Rgba a, const Rgba &b)
{
    a.r += b.r;
    a.g += b.g;
    a.b += b.b;
    a.a += b.a;
    return a;
}

/* The life, as a short result: retail keeps the sll and sra of the conversion to int at 0x2FC1CC
 * and 0x2FC4BC. With the field read in place, 508 for 514 instructions. */
static inline short EspAnim_life(EspAnim *self)
{
    return self->life;
}

/* The colour keys at the node's age; white past the last one, color2 while colorT is set. */
static inline Rgba EspAnim_keyColor(EspAnim *self)
{
    unsigned int i;
    float age = self->time;
    int now;

    if (self->col.keys.rgb[0].t == 1.0f) {
        return Rgba(self->col.keys.rgb[0].r, self->col.keys.rgb[0].g, self->col.keys.rgb[0].b,
                    1.0f);
    }
    now = age;
    for (i = 0; i < ESP_COLOR_KEY_NUM - 1; i++) {
        float frame;

        if (self->colorT > 0.0f) {
            return self->color2;
        }
        if (self->unk185 != 0) {
            frame = (now + self->unk185) % EspAnim_life(self);
        } else {
            frame = now;
        }
        /* (int): a key starts on a whole frame (0x2FC4E0). */
        if (frame <= (int)(self->col.keys.rgb[i + 1].t * EspAnim_life(self) + 0.0001f)) {
            float t = (age / EspAnim_life(self) - self->col.keys.rgb[i].t)
                      / (self->col.keys.rgb[i + 1].t - self->col.keys.rgb[i].t);
            Rgba from(self->col.keys.rgb[i].r, self->col.keys.rgb[i].g, self->col.keys.rgb[i].b,
                      1.0f);
            Rgba to(self->col.keys.rgb[i + 1].r, self->col.keys.rgb[i + 1].g,
                    self->col.keys.rgb[i + 1].b, 1.0f);
            Rgba a = Rgba_scale(from, 1.0f - t);
            Rgba b = Rgba_scale(to, t);

            return Rgba_add(a, b);
        }
    }
    return Rgba(1.0f, 1.0f, 1.0f, 1.0f);
}

/* The alpha keys at the node's age; 1.0 past the last one. */
static inline float EspAnim_keyAlpha(EspAnim *self)
{
    unsigned int i;
    float age = self->time;
    float life;
    int frame;

    if (self->col.keys.alpha[0].t == 1.0f) {
        return self->col.keys.alpha[0].a;
    }
    frame = age;
    life = EspAnim_life(self);
    for (i = 0; i < ESP_COLOR_KEY_NUM - 1; i++) {
        /* (int): as above (0x2FC614). */
        if (frame <= (int)(self->col.keys.alpha[i + 1].t * life + 0.0001f)) {
            float t = (age / life - self->col.keys.alpha[i].t)
                      / (self->col.keys.alpha[i + 1].t - self->col.keys.alpha[i].t);

            return self->col.keys.alpha[i].a * (1.0f - t) + self->col.keys.alpha[i + 1].a * t;
        }
    }
    return 1.0f;
}

/* A fade that isn't on the clock multiplies the colour by its rates; on the clock (or in slow
 * motion) it takes off the step the last frame worked out from them. */
__attribute__((section(".text.func_002FC1A0")))
int func_002FC1A0(EspAnim *self)
{
    switch (self->colorMode) {
    case ESP_COLOR_KEYS: {
        float alpha;

        if (EspAnim_life(self) < 0) {
            return 0;
        }
        self->color = EspAnim_keyColor(self);
        alpha = EspAnim_keyAlpha(self);
        self->color.a = alpha;
        if (self->unk186 & 1) {
            self->color.r *= self->rgba[0] * (1.0f / 255.0f);
            self->color.g *= self->rgba[1] * (1.0f / 255.0f);
            self->color.b *= self->rgba[2] * (1.0f / 255.0f);
            self->color.a = alpha * (self->rgba[3] * (1.0f / 255.0f));
        }
        break;
    }
    case ESP_COLOR_FADE: {
        espSpawn *rec = self->data;

        if (rec->fadeIn < self->key) {
            if (self->key < rec->fadeIn + rec->hold) {
                return 0;
            }
            if ((!(self->data->flags & ESP_DATA_PAUSE) && (self->u.byte[1] & ESP_ANIM_CLOCK_B1))
                || (GAMEWORK_AT(flags5E4) & SYSFLAG_SLOWMO)) {
                self->color.r -=
                    self->col.fade.step[0] * (ESP_SYS_CLOCK.rate * D_007474A0.timeScale);
                self->color.g -=
                    self->col.fade.step[1] * (ESP_SYS_CLOCK.rate * D_007474A0.timeScale);
                self->color.b -=
                    self->col.fade.step[2] * (ESP_SYS_CLOCK.rate * D_007474A0.timeScale);
                self->color.a -=
                    self->col.fade.step[3] * (ESP_SYS_CLOCK.rate * D_007474A0.timeScale);
            } else {
                self->color.r *= self->col.fade.rate[0];
                self->color.g *= self->col.fade.rate[1];
                self->color.b *= self->col.fade.rate[2];
                self->color.a *= self->col.fade.rate[3];
            }
            if (self->color.r > 1.0f) {
                self->color.r = 1.0f;
            }
            if (self->color.g > 1.0f) {
                self->color.g = 1.0f;
            }
            if (self->color.b > 1.0f) {
                self->color.b = 1.0f;
            }
            if (self->color.a > 1.0f) {
                self->color.a = 1.0f;
            }
            if (self->color.a < 0.005f) {
                UpdateObjByIndexedOp_2FBE50(self);
                return 1;
            }
            if (!(self->data->flags & ESP_DATA_PAUSE)) {
                FxTrailColor next;

                next.r = self->color.r * self->col.fade.rate[0];
                next.g = self->color.g * self->col.fade.rate[1];
                next.b = self->color.b * self->col.fade.rate[2];
                next.a = self->color.a * self->col.fade.rate[3];
                self->col.fade.step[0] = self->color.r - next.r;
                self->col.fade.step[1] = self->color.g - next.g;
                self->col.fade.step[2] = self->color.b - next.b;
                self->col.fade.step[3] = self->color.a - next.a;
            }
        } else if (rec->fadeIn != 0) {
            float f = self->time / rec->fadeIn;

            if (f > 1.0f) {
                f = 1.0f;
            }
            self->color.a = self->col.fade.alphaTo * f;
        }
        break;
    }
    default:
        /* (unsigned char): retail reads unk102, a char, with lbu (0x2FC988). */
        func_002D9F68(self, D_0044FA10, (unsigned char)self->unk102, self->colorMode);
        break;
    }
    return 0;
}

}
