/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/capVu0.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

#define PHASE_TO_RAD 0.0030679617f      /* pi / 0x400 */

/* Whether y follows x: bit 7 of the record's second byte. The unsigned long local is what matches
 * (dsrl 7, 0x2FD140): as unsigned int, or tested with & 0x80, 3 words differ (of 301). */
static __inline__ unsigned long espSpawn_uniform(const espSpawn *rec)
{
    unsigned long bits = rec->opt.byte[1];

    return bits >> 7;
}

/* The scale factor the keyframes give at the node's current age, 1.0 past the last key. */
static __inline__ float EspAnim_keyScale(EspAnim *self)
{
    float t = self->time;
    int frame = t;
    float life = self->life;
    unsigned int i;                     /* as int, 1 word differs (of 301) */

    for (i = 0; i < 3; i++) {
        /* (int): the key's time in whole frames (0x2FD0F4). */
        if (frame <= (int)(self->scale.keys.key[i + 1].t * life)) {
            float f = (t / life - self->scale.keys.key[i].t)
                      / (self->scale.keys.key[i + 1].t - self->scale.keys.key[i].t);

            return self->scale.keys.key[i].v * (1.0f - f) + self->scale.keys.key[i + 1].v * f;
        }
    }
    return 1.0f;
}

/* Step an effect node's scale. scaleMode 1 or ESP_ANIM_KEYSCALE: the keyframes at the node's age
 * (0x2FD0B4..0x2FD1AC). scaleMode 0: add the speed, times the clock when the node runs on it or
 * the game is slowed, and stop at each nonzero maximum (0x2FD1B8..0x2FD324). scaleMode 2: a damped
 * speed plus a sine wave per axis; on the clock or slowed, it returns without a change while key ==
 * keyPrev (0x2FD334..0x2FD374). There x takes the value after its speed is added, y the one before
 * (0x2FD388), and the y wave stands still while y follows x (0x2FD448). Any other mode keeps the
 * scale. y follows x when the record says so (espSpawn_uniform). */
__attribute__((section(".text.func_002FD078")))
void func_002FD078(EspAnim *self)
{
    cVec sc;

    CopyVec16From20_B62E0(&sc, &self->base);
    if (self->scaleMode == ESP_SCALE_KEYS || (self->u.flags & ESP_ANIM_KEYSCALE)) {
        float s = EspAnim_keyScale(self);

        sc.x = self->scale.keys.x * s;
        sc.y = self->scale.keys.y * s;
        if (espSpawn_uniform(self->data))
            sc.y = sc.x;
    } else if (self->scaleMode == ESP_SCALE_SPEED) {
        if (((self->data->flags & ESP_DATA_PAUSE) == 0 && (self->u.flags & ESP_ANIM_CLOCK)) ||
            (D_007474A0.flags5E4 & SYSFLAG_SLOWMO)) {
            float k = D_00741DC0 * D_00747A14;

            sc.x += self->scale.speed.vx * k;
            sc.y += self->scale.speed.vy * k;
        } else {
            sc.x += self->scale.speed.vx;
            sc.y += self->scale.speed.vy;
        }
        if (self->scale.speed.maxX != 0.0f) {
            if (self->scale.speed.vx > 0.0f) {
                if (self->scale.speed.maxX < sc.x)
                    sc.x = self->scale.speed.maxX;
            } else if (self->scale.speed.vx < 0.0f) {
                if (sc.x < self->scale.speed.maxX)
                    sc.x = self->scale.speed.maxX;
            }
        }
        if (self->scale.speed.maxY != 0.0f) {
            if (self->scale.speed.vy > 0.0f) {
                if (self->scale.speed.maxY < sc.y)
                    sc.y = self->scale.speed.maxY;
            } else if (self->scale.speed.vy < 0.0f) {
                if (sc.y < self->scale.speed.maxY)
                    sc.y = self->scale.speed.maxY;
            }
        }
        if (espSpawn_uniform(self->data))
            sc.y = sc.x;
    } else if (self->scaleMode == ESP_SCALE_WAVE) {
        if (((self->data->flags & ESP_DATA_PAUSE) == 0 && (self->u.flags & ESP_ANIM_CLOCK)) ||
            (D_007474A0.flags5E4 & SYSFLAG_SLOWMO)) {
            if (self->key == self->keyPrev)
                return;
        }
        self->scale.wave.x += self->scale.wave.vx;
        sc.y = self->scale.wave.y;
        sc.x = self->scale.wave.x;
        self->scale.wave.vx *= self->scale.wave.dampX;
        if (self->scale.wave.speedX != 0) {
            self->scale.wave.phaseX += self->scale.wave.speedX;
            if (self->scale.wave.phaseX > 0x400)
                self->scale.wave.phaseX -= 0x800;
            if (self->scale.wave.phaseX < -0x400)
                self->scale.wave.phaseX += 0x800;
            sc.x += self->scale.wave.ampX * 0.01f
                    * capVu0Sin(self->scale.wave.phaseX * PHASE_TO_RAD);
        }
        if (espSpawn_uniform(self->data)) {
            sc.y = sc.x;
        } else {
            self->scale.wave.y += self->scale.wave.vy;
            self->scale.wave.vy *= self->scale.wave.dampY;
            if (self->scale.wave.speedY != 0) {
                self->scale.wave.phaseY += self->scale.wave.speedY;
                if (self->scale.wave.phaseY > 0x400)
                    self->scale.wave.phaseY -= 0x800;
                if (self->scale.wave.phaseY < -0x400)
                    self->scale.wave.phaseY += 0x800;
                sc.y += self->scale.wave.ampY * 0.01f
                        * capVu0Sin(self->scale.wave.phaseY * PHASE_TO_RAD);
            }
        }
    }
    cNode_setLocalScale(&self->base, &sc);
}
