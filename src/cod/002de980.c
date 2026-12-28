/* sn-2.95.3-136 matched TU. */
#include "godhand/cloth.h"
#include "godhand/cEmLinked.h"

extern ClothSphere D_0061A9A0[];
extern ClothSphere D_0061AA00[];
extern ClothSphere D_0061AAC0[];
extern ClothSphere D_0061ABB0[];
extern ClothSphere D_0061AC10[];
extern ClothSphere D_0061ACD0[];
extern ClothSphere D_0061AD90[];
extern ClothSphere D_0061AF10[];
extern ClothSphere D_0061B030[];
extern ClothSphere D_0061B150[];

extern unsigned char D_003C35A0[];
extern unsigned char D_003C35A8[];
extern unsigned char D_003C35B0[];
extern float D_003C35B8[];
extern float D_003C35C8[];
extern float D_003C35D8[];
extern unsigned char D_003C35E8[];
extern unsigned char D_003C35F0[];
extern unsigned char D_003C35F8[];
extern float D_003C3600[];
extern float D_003C3618[];
extern float D_003C3630[];
extern unsigned char D_003C3648[];
extern unsigned char D_003C3658[];
extern unsigned char D_003C3668[];
extern float D_003C3678[];
extern float D_003C36A0[];
extern float D_003C36C8[];
extern unsigned char D_003C36F0[];
extern unsigned char D_003C36F8[];
extern unsigned char D_003C3700[];
extern float D_003C3708[];
extern float D_003C3720[];
extern float D_003C3738[];
extern unsigned char D_003C3750[];
extern unsigned char D_003C3758[];
extern unsigned char D_003C3760[];
extern float D_003C3768[];
extern float D_003C3788[];
extern float D_003C37A8[];
extern unsigned char D_003C37C8[];
extern unsigned char D_003C37D0[];
extern unsigned char D_003C37D8[];
extern float D_003C37E0[];
extern float D_003C3800[];
extern float D_003C3820[];
extern unsigned char D_003C3840[];
extern unsigned char D_003C3848[];
extern unsigned char D_003C3850[];
extern float D_003C3858[];
extern unsigned char D_003C3868[];
extern unsigned char D_003C3870[];
extern unsigned char D_003C3878[];
extern float D_003C3880[];
extern unsigned char D_003C3890[];
extern unsigned char D_003C38A0[];
extern unsigned char D_003C38B0[];
extern float D_003C38C0[];
extern float D_003C38E8[];
extern float D_003C3910[];
extern unsigned char D_003C3938[];
extern unsigned char D_003C3948[];
extern unsigned char D_003C3958[];
extern float D_003C3968[];
extern float D_003C3990[];
extern float D_003C39B8[];
extern unsigned char D_003C39E0[];
extern unsigned char D_003C39E8[];
extern unsigned char D_003C39F0[];
extern float D_003C39F8[];
extern float D_003C3A10[];
extern float D_003C3A28[];
extern unsigned char D_003C3A40[];
extern unsigned char D_003C3A50[];
extern unsigned char D_003C3A60[];
extern float D_003C3A70[];
extern float D_003C3A98[];
extern float D_003C3AC0[];
extern unsigned char D_003C3AE8[];
extern unsigned char D_003C3AF0[];
extern unsigned char D_003C3AF8[];
extern float D_003C3B00[];
extern float D_003C3B20[];
extern float D_003C3B40[];

/* Bare-block macros rather than an inline function so SN keeps retail's
 * immediate/constant load order (EM_CLOTH_BODY as an inline function: 40
 * words off). The simple variant stores owner before atNum, as cases 0x223
 * and 0x266 do in retail; EM_CLOTH_BODY (case 0x244 among them) stores atNum
 * first. The simple variant in EM_CLOTH_BODY's order: 4 words off. */
#define EM_CLOTH_BODY(c, tmp, n, jnt, par, chd, t28, t2C, t30, sph, nsph, \
                      f3C, f40, own, fl, dy, dz)                          \
    {                                                                     \
        (c)->numJoints = (n);                                             \
        (c)->joint = (jnt);                                               \
        (c)->pLeft = 0;                                                   \
        (c)->pRight = 0;                                                  \
        (c)->pUpLeft = 0;                                                 \
        (c)->pUpRight = 0;                                                \
        (c)->parent = (par);                                              \
        (c)->child = (chd);                                               \
        (c)->pMax = (t28);                                                \
        (c)->pWindSin = (t2C);                                            \
        (c)->pWindRate = (t30);                                           \
        (c)->spheres = (sph);                                             \
        (c)->pGravity = 0;                                                \
        (c)->pRate = 0;                                                   \
        (c)->atNum = (nsph);                                              \
        (c)->owner = (own);                                               \
        (c)->gravity = (f3C);                                             \
        (c)->rate = (f40);                                                \
        (c)->bundleNum = 1;                                               \
        (c)->windSin = 0.0f;                                              \
        (c)->stretchy = 0.1f;                                             \
        (c)->unk50 = 0.5f;                                                \
        (c)->flag = (fl);                                                 \
        (c)->pPtbl = 0;                                                   \
        cVec_set4((tmp), 0.0f, (dy), (dz), 1.0f);                         \
        cVec_copy3(&(c)->drift, (tmp));                                   \
    }

#define EM_CLOTH_SET(c, tmp, obj, mdl, n, jnt, par, chd, t28, t2C, t30,   \
                     sph, nsph, f3C, f40, own, fl, dy, dz, a3, a4)        \
    {                                                                     \
        EM_CLOTH_BODY(c, tmp, n, jnt, par, chd, t28, t2C, t30, sph, nsph, \
                      f3C, f40, own, fl, dy, dz)                          \
        (c)->unk70 = 1.0471976f;                                          \
        PenClothSet((obj), (c), (mdl), (a3), (a4));                       \
    }

#define EM_CLOTH_SET_SIMPLE(c, tmp, obj, mdl, n, jnt, par, chd, t28, a4)  \
    {                                                                     \
        (c)->numJoints = (n);                                             \
        (c)->joint = (jnt);                                               \
        (c)->pLeft = 0;                                                   \
        (c)->pRight = 0;                                                  \
        (c)->pUpLeft = 0;                                                 \
        (c)->pUpRight = 0;                                                \
        (c)->parent = (par);                                              \
        (c)->child = (chd);                                               \
        (c)->pMax = (t28);                                                \
        (c)->pWindSin = 0;                                                \
        (c)->pWindRate = 0;                                               \
        (c)->spheres = 0;                                                 \
        (c)->pGravity = 0;                                                \
        (c)->pRate = 0;                                                   \
        (c)->owner = 0;                                                   \
        (c)->atNum = 0;                                                   \
        (c)->gravity = 0.015f;                                            \
        (c)->rate = 0.8f;                                                 \
        (c)->bundleNum = 1;                                               \
        (c)->windSin = 0.0f;                                              \
        (c)->stretchy = 0.1f;                                             \
        (c)->unk50 = 0.5f;                                                \
        (c)->flag = 0;                                                    \
        (c)->pPtbl = 0;                                                   \
        cVec_set4((tmp), 0.0f, 0.0f, 0.0f, 1.0f);                         \
        cVec_copy3(&(c)->drift, (tmp));                                   \
        (c)->unk70 = 1.0471976f;                                          \
        PenClothSet((obj), (c), (mdl), 0.1f, (a4));                       \
    }

/* Populate cloth's tables, collision spheres, drift and wind step for enemy
 * number emNo and initialise the step via PenClothSet. Returns immediately
 * when self, pen or cloth is null, and does nothing for an unhandled emNo;
 * cases 0x252 and 0x256 pick between two tables using self->actorId. */
__attribute__((section(".text.EmClothInit")))
void EmClothInit(int emNo, cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth)
{
    cVec drift; /* one temporary for every case; a block-local one per case: 895 words off */

    if (self == 0 || pen == 0 || cloth == 0) {
        return;
    }
    switch (emNo) {
    case 0x250:
    case 0x251:
        EM_CLOTH_SET(cloth, &drift, self, pen, 4, D_003C35A0, D_003C35A8,
                     D_003C35B0, D_003C35B8, D_003C35C8, D_003C35D8,
                     D_0061A9A0, 2, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.1f, 0.0f)
        break;
    case 0x214:
    case 0x215:
        EM_CLOTH_SET(cloth, &drift, self, pen, 5, D_003C35E8, D_003C35F0,
                     D_003C35F8, D_003C3600, D_003C3618, D_003C3630,
                     D_0061AA00, 4, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.1f, 0.0f)
        break;
    case 0x21C:
        EM_CLOTH_SET(cloth, &drift, self, pen, 10, D_003C3648, D_003C3658,
                     D_003C3668, D_003C3678, D_003C36A0, D_003C36C8,
                     D_0061AAC0, 5, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.1f, 0.0f)
        break;
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        EM_CLOTH_SET(cloth, &drift, self, pen, 6, D_003C36F0, D_003C36F8,
                     D_003C3700, D_003C3708, D_003C3720, D_003C3738,
                     D_0061ABB0, 2, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR | CLOTH_F_DRIFT,
                     0.02f, -0.02f, 0.1f, 0.0f)
        break;
    case 0x256:
        if (self->actorId == 0x256 || self->actorId == 0x258 || self->actorId == 0x2A6) {
            EM_CLOTH_SET(cloth, &drift, self, pen, 8, D_003C3750, D_003C3758,
                         D_003C3760, D_003C3768, D_003C3788, D_003C37A8,
                         D_0061AC10, 4, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                         0.0f, 0.0f, 0.1f, 0.0f)
        } else {
            EM_CLOTH_SET(cloth, &drift, self, pen, 8, D_003C37C8, D_003C37D0,
                         D_003C37D8, D_003C37E0, D_003C3800, D_003C3820,
                         D_0061ACD0, 4, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                         0.0f, 0.0f, 0.05f, 0.0f)
        }
        break;
    case 0x223:
        EM_CLOTH_SET_SIMPLE(cloth, &drift, self, pen, 4, D_003C3840,
                            D_003C3848, D_003C3850, D_003C3858, 0.1f)
        break;
    case 0x242:
    case 0x243:
        EM_CLOTH_SET(cloth, &drift, self, pen, 10, D_003C3890, D_003C38A0,
                     D_003C38B0, D_003C38C0, D_003C38E8, D_003C3910,
                     D_0061AD90, 8, 0.005f, 0.5f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.1f, 0.0f)
        break;
    case 0x2A0:
        EM_CLOTH_SET(cloth, &drift, self, pen, 10, D_003C3938, D_003C3948,
                     D_003C3958, D_003C3968, D_003C3990, D_003C39B8,
                     D_0061AF10, 6, 0.005f, 0.5f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.06f, 0.0f)
        break;
    case 0x252:
        /* unk70 sits inside each branch before the shared call, or SN merges
         * case 0x2A0 into this else branch (one store after the if/else:
         * 902 words against 951, 142 off). */
        if (self->actorId == 0x252 || self->actorId == 0x2A6) {
            EM_CLOTH_BODY(cloth, &drift, 6, D_003C39E0, D_003C39E8, D_003C39F0,
                          D_003C39F8, D_003C3A10, D_003C3A28, D_0061B030, 6,
                          0.005f, 0.5f, self, CLOTH_F_NO_FLOOR, 0.0f, 0.0f)
            cloth->unk70 = 1.0471976f;
        } else {
            EM_CLOTH_BODY(cloth, &drift, 10, D_003C3A40, D_003C3A50, D_003C3A60,
                          D_003C3A70, D_003C3A98, D_003C3AC0, D_0061B150, 6,
                          0.005f, 0.5f, self, CLOTH_F_NO_FLOOR, 0.0f, 0.0f)
            cloth->unk70 = 1.0471976f;
        }
        PenClothSet(self, cloth, pen, 0.06f, 0.0f);
        break;
    case 0x266:
        EM_CLOTH_SET_SIMPLE(cloth, &drift, self, pen, 3, D_003C3868,
                            D_003C3870, D_003C3878, D_003C3880, 0.3f)
        break;
    case 0x244:
        EM_CLOTH_SET(cloth, &drift, self, pen, 8, D_003C3AE8, D_003C3AF0,
                     D_003C3AF8, D_003C3B00, D_003C3B20, D_003C3B40,
                     0, 0, 0.015f, 0.8f, self, CLOTH_F_NO_FLOOR,
                     0.0f, 0.0f, 0.1f, 0.0f)
        break;
    }
}
