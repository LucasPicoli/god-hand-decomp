/* sn-2.95.3-136 matched TU. */
/* C++ for the vector operators and the helpers that take references or return by value; C has
 * neither. */
extern "C" {

#include "godhand/espSys.h"
#include "godhand/cObjBase.h"
#include "godhand/cNode.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/rand.h"

}
#include "godhand/cVecOps.h"

/* The colour c times s, and a plus b. The helpers are our guess: retail's stack temporaries of
 * mode 0's mix (0x3022D8 to 0x30244C) come out with both taking references. */
static inline FxTrailColor espColor_scale(const FxTrailColor &c, float s)
{
    FxTrailColor r = c;

    r.r *= s;
    r.g *= s;
    r.b *= s;
    r.a *= s;
    return r;
}

static inline FxTrailColor espColor_add(const FxTrailColor &a, const FxTrailColor &b)
{
    FxTrailColor r = a;

    r.r += b.r;
    r.g += b.g;
    r.b += b.b;
    r.a += b.a;
    return r;
}

/* Bit n of a word, in 64 bits: retail shifts with dsrl (0x301178, 0x3018D8). The helper is our
 * guess; with the shift written in place, 8 words differ (of 1574). */
static inline unsigned long bitOf(unsigned long word, int n)
{
    return word >> n & 1;
}

/* Sets all four parts. The helper is our guess: retail stores the 1.0f colour through its address
 * (0x302164 to 0x30216C). With the stores in place, 1568 for 1574 instructions. */
static inline void setColor(FxTrailColor &c, float r, float g, float b, float a)
{
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
}

/* 1 when any bit of mask is set in flags. The helper is our guess: retail keeps andi and sltu
 * (0x3012D0 to 0x3012E8, 0x301324 to 0x30133C) where the test in place folds to a shift.
 * With it in place at those two, 6 words differ (of 1574). */
static inline int espFlagOn(unsigned int flags, unsigned int mask)
{
    return (flags & mask) != 0;
}

/* The texture sheet's size, and the pivot. The helpers are our guess: retail loads both values
 * before it stores either (0x301024 to 0x301030, 0x301034 to 0x301040). With the assignments in
 * place, 4 and 2 words differ (of 1574). */
static inline void EspAnim_setSheet(EspAnim *self, int cols, int rows)
{
    self->rows = rows;
    self->cols = cols;
}

static inline void EspAnim_setPivot(EspAnim *self, float x, float y)
{
    self->pivotX = x;
    self->pivotY = y;
}

extern "C" {

/* Set up a node from spawn record rec and the request req.
 * - Lock: req->unk4C when it is -3, -2 or 0 and up, else rec->lock; any lock but -4 attaches
 *   self to emitter (0x300F68..0x300F88).
 * - Textures: texArg is (t32Kind, modelNo), or (0, 0xFF) when that is missing (0x300FC0); texArg2
 *   is (t32Kind, t32IdxB) when rec->flags has 0x8000000, else the same (0x300FEC).
 * - Owner: rec->opt.bits 0x200 or rec->lock -4 clears self->u.sflags 0x800000 and 0x1000000 and
 *   drops the owner (0x301060); otherwise rec->opt.bits 0x80000, 0x40000 and 0x20000 set or
 *   clear self->u.sflags bits 31..29, and self->u.sflags gets 0x1000000 (0x301084).
 * - self->u.sflags bits from the record (0x3010C4..0x301370); 0x10000000 and 0x8000000 are a
 *   random bit when rec->opt.bits has 0x800000 or 0x400000 (0x3012C4, 0x301318).
 * - Frame: random below cols * rows when rec->opt.bits has 0x1000, else rec->frame when it is
 *   0..cols * rows - 1, else 0 (0x301404); frame count rec->cellNum, or cols * rows when that
 *   is 0 or less (0x301464); life req->unk44, or rec->life when that is 0; -1 for 0 (0x301480).
 * - Scale by scaleMode (0x3014A0): 2 a wave; 1 or rec->opt.bits 0x800 keyframes; else a speed.
 * - Position by posMode (0x30188C): 0 one random offset on the axes rec->opt.bits bits 6..4
 *   pick, 1 a random offset per axis; mirror (req->flags bit 7) negates y and z.
 * - Rotation by rotMode (0x301AB4): 0 random on the axes rec->opt.bits bits 31..29 pick, 1
 *   random per axis; lock -4 adds req->unk20 less (256, 224) unless rec->flags has 0x800000,
 *   then divides by req->size; ESP_DATA_SWING adds a sine and cosine wave (0x301C24).
 * - Velocity by moveMode, 0 for 2 and up (0x301DE8): 0 a random direction around rec->dir at a
 *   random speed, 1 random per axis.
 * - Colour by colorMode (0x302150); in modes 0 and 1 a request colour other than white goes
 *   into rgba (0x302188); mode 0 mixes in a random colour by colorT (0x3022D8).
 * - rec->opt.bits 0x1000000 negates rotSpeed when func_0031D108 is above 0 (0x302664); rec->flags
 *   0x40000 or 0x8000 copy the owner's mode and phase (0x30271C). */
__attribute__((section(".text.func_00300EF8")))
void func_00300EF8(EspAnim *self, struct espEmitter *emitter, espSpawn *rec, cEffectParam *req,
                   int no, cGameObj *owner, int killer, int killId, int parent, int kind,
                   unsigned int emitFlags, unsigned int seed, unsigned short span)
{
    cVec v;
    cVec w;
    unsigned long mirror;
    int on;
    int lock;
    void *t32;
    unsigned int idx;
    short life;
    int n;

    /* unsigned long is 64-bit under SN: retail shifts with dsrl (0x300F50). */
    mirror = req->flags >> 7 & 1;
    self->seed = seed;
    self->effNo = no;
    self->killOwner = (cGameObj *)killer;       /* cast: the emitter keeps it as an int */
    self->owner = (struct FxTrailOwner *)owner; /* cast: FxTrailOwner is the node's view of it */
    self->killId = killId;
    self->link = (struct cObjLink *)req->unk78; /* cast: cEffectParam keeps it as an int */
    {
        int part = req->unk4C;

        lock = rec->lock;
        if (part >= -3 && part != -1)
            lock = part;
    }
    if (lock != -4)
        func_002B5D58(self, emitter);
    self->effFlags = parent;
    self->frameEnd = span;
    self->data = rec;
    self->lod = rec->lod;
    t32 = espSys_getEffT32Addr(D_007419A0, rec->t32Kind, rec->modelNo);
    if (t32 == 0)
        t32 = espSys_getEffT32Addr(D_007419A0, 0, 0xFF);
    self->texArg = (int)t32; /* cast: func_00151398 takes the texture as an int */
    if (rec->flags & 0x8000000)
        t32 = espSys_getEffT32Addr(D_007419A0, self->data->t32Kind, self->data->t32IdxB);
    self->texArg2 = (int)t32; /* cast: as texArg */
    self->effKind = kind;
    EspAnim_setSheet(self, rec->cols, rec->rows);
    EspAnim_setPivot(self, rec->pivotX, rec->pivotY);
    /* The clearing arm first, as retail lays it out (0x301060; the other arm 0x301084). */
    if ((rec->opt.bits & 0x200) || rec->lock == -4) {
        self->u.sflags &= ~0x800000;
        self->u.sflags &= ~0x1000000;
        self->owner = 0;
    } else {
        self->width = rec->width;
        if (rec->opt.bits & 0x80000)
            self->u.sflags |= 0x80000000;
        else
            self->u.sflags &= ~0x80000000;
        if (rec->opt.bits & 0x40000)
            self->u.sflags |= 0x40000000;
        else
            self->u.sflags &= ~0x40000000;
        if (rec->opt.bits & 0x20000)
            self->u.sflags |= 0x20000000;
        else
            self->u.sflags &= ~0x20000000;
        self->u.sflags |= 0x1000000;
    }
    /* Byte 1: retail reads bit 8 with lbu 0x1 (0x301140). */
    if (rec->opt.byte[1] & 1)
        self->u.sflags |= 0x100000;
    else
        self->u.sflags &= ~0x100000;
    if (bitOf(rec->opt.bits, 3))
        self->u.sflags |= 0x80000;
    else
        self->u.sflags &= ~0x80000;
    if (rec->opt.bits & 0x1)
        self->u.sflags |= 0x1000;
    else
        self->u.sflags &= ~0x1000;
    if (rec->flags & 0x4000000)
        self->u.sflags |= 0x800;
    else
        self->u.sflags &= ~0x800;
    if (rec->flags & 0x2000000)
        self->u.sflags |= 0x400;
    else
        self->u.sflags &= ~0x400;
    if (rec->flags & 0x1000000)
        self->u.sflags |= 0x200;
    else
        self->u.sflags &= ~0x200;
    if (!(rec->flags & ESP_DATA_PAUSE)) {
        if (emitFlags & 0x1000000)
            self->u.sflags |= ESP_ANIM_CLOCK;
        else
            self->u.sflags &= ~ESP_ANIM_CLOCK;
    }
    if (req->flags & 0x40)
        self->u.sflags &= ~ESP_ANIM_CLOCK;
    if (rec->flags & 0x80000)
        self->u.sflags |= 0x80;
    else
        self->u.sflags &= ~0x80;
    if (rec->opt.bits & 0x800000)
        on = func_0031D098(&self->seed) & 1;
    else
        on = espFlagOn(rec->opt.bits, 0x4000);
    if (on)
        self->u.sflags |= 0x10000000;
    else
        self->u.sflags &= ~0x10000000;
    if (rec->opt.bits & 0x400000)
        on = func_0031D098(&self->seed) & 1;
    else
        on = espFlagOn(rec->opt.bits, 0x2000);
    if (on)
        self->u.sflags |= 0x8000000;
    else
        self->u.sflags &= ~0x8000000;
    {
        /* A signed local: retail loads the byte with lb (0x30136C). */
        signed char b = rec->unk0BF;

        self->unk103 = b;
    }
    if (rec->opt.bits & 0x200000)
        self->u.sflags |= 0x4000000;
    else
        self->u.sflags &= ~0x4000000;
    if (rec->opt.bits & 0x100000)
        self->u.sflags |= 0x2000000;
    else
        self->u.sflags &= ~0x2000000;
    {
        unsigned char b = rec->unk130;

        self->unk23E = self->unk23F = b;
        self->unk240 = b;
    }
    idx = 0;
    if (rec->opt.bits & 0x1000) {
        idx = func_0031D098(&self->seed) % (rec->cols * rec->rows);
    } else {
        int f = rec->frame;

        if (f >= 0) {
            if (f < rec->cols * rec->rows)
                idx = f;
        }
    }
    self->cell = idx;
    n = rec->cellNum;
    self->cellNum = n > 0 ? n : rec->cols * rec->rows;
    life = req->unk44 != 0 ? req->unk44 : rec->life;
    self->life = life;
    if (life == 0)
        self->life = -1;
    {
        int mode = self->scaleMode = rec->scaleMode;

        if (mode == ESP_SCALE_WAVE) {
            self->scale.wave.x = rec->sx + rec->sa * func_0031D108(&self->seed);
            self->scale.wave.y = rec->sy + rec->sb * func_0031D108(&self->seed);
            self->scale.wave.vx = rec->s.wave.vx;
            self->scale.wave.vy = rec->s.wave.vy;
            self->scale.wave.dampX = rec->s.wave.dampX;
            self->scale.wave.dampY = rec->s.wave.dampY;
            self->scale.wave.ampX = rec->s.wave.ampX;
            self->scale.wave.ampY = rec->s.wave.ampY;
            self->scale.wave.speedX = rec->s.wave.speedX;
            self->scale.wave.speedY = rec->s.wave.speedY;
            self->scale.wave.phaseX = 0;
            self->scale.wave.phaseY = 0;
            if (req->size != 1.0f) {
                self->scale.wave.x *= req->size;
                self->scale.wave.y *= req->size;
                self->scale.wave.vx *= req->size;
                self->scale.wave.vy *= req->size;
                /* (short), twice: g++ warns on a float assigned to a short. */
                self->scale.wave.ampX = (short)(self->scale.wave.ampX * req->size);
                self->scale.wave.ampY = (short)(self->scale.wave.ampY * req->size); /* as ampX */
            }
            if (bitOf(rec->opt.byte[1], 7))
                self->scale.wave.y = self->scale.wave.x;
            cVec_set4(&v, self->scale.wave.x, self->scale.wave.y, 1.0f, 1.0f);
            if (v.x == 0.0f && v.y == 0.0f) {
                v.x = 0.00001f;
                v.y = 0.00001f;
            }
            cNode_setLocalScale(&self->base, &v);
        } else {
            cVec_set4(&v, rec->sx, rec->sy, 1.0f, 1.0f);
            if (mode == ESP_SCALE_KEYS || (rec->opt.bits & 0x800)) {
                float f = rec->s.key[0].v;

                v.x = v.x * f;
                v.y = v.y * f;
                if (bitOf(rec->opt.byte[1], 7))
                    v.y = v.x;
            } else {
                float vx;
                float maxX;
                float vy;
                float maxY;

                CVEC_MUL_SCALAR(v, req->size);
                vx = rec->sa * v.x;
                maxX = rec->s.speed.maxX * v.x;
                v.x = v.x * func_0031D168(rec->s.speed.loX, rec->s.speed.hiX, &self->seed);
                if (bitOf(rec->opt.byte[1], 7)) {
                    vy = vx;
                    maxY = vx;  /* not maxX: mov.s at 0x301700 */
                    v.y = v.x;
                } else {
                    vy = rec->sb * v.y;
                    maxY = rec->s.speed.maxY * v.y;
                    v.y = v.y * func_0031D168(rec->s.speed.loY, rec->s.speed.hiY, &self->seed);
                }
                self->scale.speed.vx = vx;
                self->scale.speed.vy = vy;
                self->scale.speed.maxX = maxX;
                self->scale.speed.maxY = maxY;
            }
            if (v.x == 0.0f && v.y == 0.0f) {
                v.x = 0.00001f;
                v.y = 0.00001f;
            }
            v.z = 1.0f;
            cNode_setLocalScale(&self->base, &v);
            if (self->scaleMode == ESP_SCALE_KEYS || (rec->opt.bits & 0x800)) {
                float rx;
                float ry;
                float x;

                self->u.sflags |= ESP_ANIM_KEYSCALE;
                self->scale.keys.key[0] = rec->s.key[0];
                self->scale.keys.key[1] = rec->s.key[1];
                self->scale.keys.key[2] = rec->s.key[2];
                self->scale.keys.key[3] = rec->s.key[3];
                rx = rec->sa * func_0031D108(&self->seed);
                ry = rec->sb * func_0031D108(&self->seed);
                x = (rec->sx + rx) * req->size;
                self->scale.keys.x = x;
                self->scale.keys.y = (rec->sy + ry) * req->size;
                if (bitOf(rec->opt.byte[1], 7))
                    self->scale.keys.y = x;
            }
        }
    }
    {
        int mode;

        v.x = rec->pos[0];
        v.y = rec->pos[1];
        v.z = rec->pos[2];
        v.w = 1.0f;
        mode = rec->posMode;
        if (mode == 0) {
            float r = func_0031D168(rec->posRand[0], rec->posRand[1], &self->seed);

            if (bitOf(rec->opt.bits, 6))
                v.x += r;
            if (bitOf(rec->opt.bits, 5))
                v.y += r;
            if (bitOf(rec->opt.bits, 4))
                v.z += r;
            if (!mirror) {
                cVec_set4(&w, rec->trans[0], rec->trans[1], rec->trans[2], 1.0f);
                self->rotSpeed[0] = w.x;
                self->rotSpeed[1] = w.y;
                self->rotSpeed[2] = w.z;
            } else {
                cVec_set4(&w, rec->trans[0], -rec->trans[1], -rec->trans[2], 1.0f);
                self->rotSpeed[0] = w.x;
                self->rotSpeed[1] = w.y;
                self->rotSpeed[2] = w.z;
            }
        } else if (mode == 1) {
            cVec_set4(&w, rec->trans[0], rec->trans[1], rec->trans[2], 1.0f);
            v.x += func_0031D108(&self->seed) * rec->posRand[0];
            v.y += func_0031D108(&self->seed) * rec->posRand[1];
            v.z += func_0031D108(&self->seed) * rec->posRand[2];
            w.x += func_0031D108(&self->seed) * rec->transRand[0];
            w.y += func_0031D108(&self->seed) * rec->transRand[1];
            w.z += func_0031D108(&self->seed) * rec->transRand[2];
            if (mirror) {
                w.z = -w.z;
                w.y = -w.y;
            }
            self->rotSpeed[0] = w.x;
            self->rotSpeed[1] = w.y;
            self->rotSpeed[2] = w.z;
        }
        if (mirror) {
            v.y = -v.y;
            v.z = -v.z;
        }
        func_002B6230((char *)&self->base, &v.x); /* casts: it takes the node as bytes */
        cVec_set4(&w, rec->unk07C[0], rec->unk07C[1], rec->unk07C[2], 1.0f);
        mode = rec->rotMode;
        if (mode == 0) {
            float lo = rec->unk088[0];
            float hi = rec->unk088[1];

            if (rec->opt.bits & 0x80000000)
                w.x += func_0031D168(lo, hi, &self->seed);
            if (rec->opt.bits & 0x40000000)
                w.y += func_0031D168(lo, hi, &self->seed);
            if (rec->opt.bits & 0x20000000)
                w.z += func_0031D168(lo, hi, &self->seed);
        } else if (mode == 1) {
            w.x += func_0031D108(&self->seed) * rec->unk088[0];
            w.y += func_0031D108(&self->seed) * rec->unk088[1];
            w.z += func_0031D108(&self->seed) * rec->unk088[2];
        }
        if (lock == -4) {
            if (!(rec->flags & 0x800000)) {
                CVEC_ADD_TO(w, &req->unk20);
                w.x -= 256.0f;
                w.y -= 224.0f;
            }
            CVEC_MUL_SCALAR(w, 1.0f / req->size);
        }
        /* == 1: retail sets $s6 to 1 beside this test (0x301C30) and next reads it at the moveMode
         * test (0x302060). With a plain flag test, 122 words differ (of 1574). */
        if (espFlagOn(rec->flags, ESP_DATA_SWING) == 1) {
            float a = (rec->swingAngle + rec->swingAngleRand * func_0031D108(&self->seed))
                * 0.03141593f;
            float s;

            self->swingAngle[0] = self->swingAngle[1] = self->swingAngle[2] = a;
            self->swingAmp = rec->swingAmpRand * 0.01f * func_0031D108(&self->seed) + 1.0f;
            s = rec->swingSpeedRand * 0.0001f * func_0031D108(&self->seed) + 0.01f;
            self->swingSpeed = s;
            self->swingSpeed = s * rec->swingSpeed;
        }
        if (req->size != 1.0f) {
            float k = req->size;

            CVEC_MUL_SCALAR(w, k);
            self->swingAmp *= k;
        }
        if (mirror) {
            w.x = -w.x;
            self->swingAmp = -self->swingAmp;
        }
        if (rec->flags & ESP_DATA_SWING) {
            w.x += rec->swingSize[0] * capVu0Sin(self->swingAngle[0]) * self->swingAmp;
            w.y += rec->swingSize[1] * capVu0Cos(self->swingAngle[1]) * self->swingAmp;
            w.z += rec->swingSize[2] * capVu0Cos(self->swingAngle[2]) * self->swingAmp;
        }
        cNode_setLocalTranslation(&self->base, &w);
    }
    cVecOp u;

    self->moveMode = rec->moveMode;
    if (self->moveMode >= 2)
        self->moveMode = 0;
    if (self->moveMode == 0) {
        float r;

        u = cVecOp(rec->dir[0], rec->dir[1], rec->dir[2]);
        u = cVec_unit(u);
        r = rec->dirRand;
        if (rec->opt.bits & 0x10000000)
            u.x += func_0031D108(&self->seed) * r;
        if (rec->opt.bits & 0x8000000)
            u.y += func_0031D108(&self->seed) * r;
        if (rec->opt.bits & 0x4000000)
            u.z += func_0031D108(&self->seed) * r;
        u = cVec_unit(u) * (rec->speed + rec->speedRand * func_0031D108(&self->seed)) * req->size;
        if (mirror)
            u.x = -u.x;
        self->vel[0] = u.x;
        self->vel[1] = u.y;
        self->vel[2] = u.z;
        self->unk130 = rec->unk0A4;
        self->accel[1] = rec->unk0A8 * req->size;
    } else if (self->moveMode == 1) {
        float a = func_0031D108(&self->seed);
        float b = func_0031D108(&self->seed);
        float c = func_0031D108(&self->seed);

        u.x = (rec->dir[0] + rec->speed * a) * req->size;
        u.y = (rec->dir[1] + rec->unk0A8 * b) * req->size;
        u.z = (rec->dir[2] + rec->dirRand * c) * req->size;
        if (mirror)
            u.x = -u.x;
        self->vel[0] = u.x;
        self->vel[1] = u.y;
        self->vel[2] = u.z;
        self->unk130 = rec->unk0A4;
        if (!mirror)
            self->accel[0] = rec->speedRand * req->size;
        else
            self->accel[0] = -(rec->speedRand * req->size);
        self->accel[1] = rec->unk0B4 * req->size;
        self->accel[2] = rec->unk0B8 * req->size;
    }
    {
        FxTrailColor c;

        self->colorMode = rec->unk293;
        setColor(c, 1.0f, 1.0f, 1.0f, 1.0f);
        switch (self->colorMode) {
        case 0:
            c.a = rec->col.keys.alpha[0].a;
            c.r = rec->col.keys.rgb[0].r;
            c.g = rec->col.keys.rgb[0].g;
            c.b = rec->col.keys.rgb[0].b;
            break;
        case 1:
            c.a = rec->col.f[3];
            c.r = rec->col.f[0];
            c.g = rec->col.f[1];
            c.b = rec->col.f[2];
            break;
        }
        if (req->scale.x != 1.0f || req->scale.y != 1.0f || req->scale.z != 1.0f ||
            req->scale.w != 1.0f) {
            switch (self->colorMode) {
            case 0:
            case 1:
                self->unk186 |= 1;
                /* (unsigned char): g++ warns on a float assigned to a byte. */
                self->rgba[0] = (unsigned char)(req->scale.x * 255.0f);
                self->rgba[1] = (unsigned char)(req->scale.y * 255.0f); /* as [0] */
                self->rgba[2] = (unsigned char)(req->scale.z * 255.0f); /* as [0] */
                self->rgba[3] = (unsigned char)(req->scale.w * 255.0f); /* as [0] */
                break;
            }
        }
        if (rec->flags & 0x4000)
            /* (unsigned char): as for rgba. */
            self->unk185 = (unsigned char)(func_0031D0C0(&self->seed) * 255.0f);
        if (self->colorMode == 0) {
            float t = rec->colorT;
            float red = func_0031D0C0(&self->seed);
            float green = func_0031D0C0(&self->seed);
            float blue = func_0031D0C0(&self->seed);
            FxTrailColor rnd;

            setColor(rnd, red, green, blue, c.a);
            c = espColor_add(espColor_scale(rnd, t), espColor_scale(c, 1.0f - t));
            self->colorT = t;
            self->color2 = c;
            self->color = c;
        } else {
            self->colorT = 0.0f;
            self->color = c;
        }
        switch (self->colorMode) {
        case 0:
            self->col.keys.alpha[0] = rec->col.keys.alpha[0];
            self->col.keys.alpha[1] = rec->col.keys.alpha[1];
            self->col.keys.alpha[2] = rec->col.keys.alpha[2];
            self->col.keys.alpha[3] = rec->col.keys.alpha[3];
            self->col.keys.rgb[0] = rec->col.keys.rgb[0];
            self->col.keys.rgb[0].r = c.r;
            self->col.keys.rgb[0].g = c.g;
            self->col.keys.rgb[0].b = c.b;
            self->col.keys.rgb[1] = rec->col.keys.rgb[1];
            self->col.keys.rgb[2] = rec->col.keys.rgb[2];
            self->col.keys.rgb[3] = rec->col.keys.rgb[3];
            break;
        case 1:
            self->col.f[0] = rec->col.f[0];
            self->col.f[1] = rec->col.f[1];
            self->col.f[2] = rec->col.f[2];
            self->col.f[3] = rec->col.f[3];
            self->col.f[4] = rec->col.f[4];
            self->col.f[5] = rec->col.f[5];
            self->col.f[6] = rec->col.f[6];
            self->col.f[7] = rec->col.f[7];
            self->col.f[8] = rec->col.f[8];
            self->col.f[9] = rec->col.f[9];
            self->col.f[10] = rec->col.f[10];
            self->col.f[11] = rec->col.f[11];
            break;
        }
    }
    self->unk247[0] = rec->unk129;
    self->nearStart = rec->nearStart;
    self->depthRange = rec->depthRange;
    self->farEnd = rec->farEnd;
    self->lift = -rec->lift;
    if ((rec->opt.bits & 0x1000000) && func_0031D108(&self->seed) > 0.0f) {
        cVec r;

        cVec_set4(&r, self->rotSpeed[0], self->rotSpeed[1], self->rotSpeed[2], 1.0f);
        CVEC_MUL_SCALAR(r, -1.0f);
        self->rotSpeed[0] = r.x;
        self->rotSpeed[1] = r.y;
        self->rotSpeed[2] = r.z;
    }
    /* casts: a node set up here keeps the actor itself in owner */
    if (rec->flags & 0x40000) {
        if (self->owner != 0) {
            self->ownerMode = ((cGameObj *)self->owner)->mode;
            self->ownerPhase = ((cGameObj *)self->owner)->phase;
        }
    } else if ((rec->flags & 0x8000) && self->owner != 0) {
        self->ownerMode = ((cGameObj *)self->owner)->mode;
        self->ownerPhase = ((cGameObj *)self->owner)->phase;
    }
}

}
