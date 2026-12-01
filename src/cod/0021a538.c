/* SN ProDG ee-gcc 2.95.3 matched TU. */
/* src/cod/0021a538.c - func_0021A538, an enemy's attack step.
 *
 * One entry of the enemy step table at 0x003BF274. self is the enemy, and
 * its step byte picks the work:
 *
 *   step 0  Pick an attack for the enemy number (emNo, 0x200..0x27E) and the
 *           game level. Each attack sets the hit parameters
 *           (StoreMotionParamsBoth_2609A8 and its two halves) and a motion
 *           pair motA..motB from the pack's offset table. At the top level a
 *           third table slot replaces motB. The level scales timerA, the
 *           motion starts, and timer keeps the facing at the start.
 *   step 1  While timerA runs, turn timer and rot.y toward the player with
 *           Turn_dest. Count timer2 down by speedRate. When the motion ends,
 *           func_002705D8 picks the next action, or the enemy moves to phase
 *           0x6C when the player has bit 0x1000 of its 0x15F4 flags set.
 *           While the motion runs, step 1 falls into the default arm.
 *   other   Per-frame work during the motion: hit parameter changes on
 *           motion flag 2, the weapon orientation of enemy 0x224, and the
 *           counter test from level 3 up.
 *
 * In this step timer (0x600) is the facing angle the turn works on, not a
 * countdown.
 *
 * Byte-exact under sn-2.95.3-136. The 13 jump tables stay in the split
 * rodata blob (D_00437150..D_00437580): compile_units[].extern_jtbl deletes
 * the tables this TU emits and points each %hi/%lo at the blob symbol, and
 * config/jtbl_extern_words.txt keeps the 13 labelled head entries as raw
 * words. The body keeps the steering that matched it: block-local `base`
 * temps, per-site copies of shared tails, split slot reads (EM_RES_SLOT then
 * the add) and the declaration order of the locals. Renaming a local is
 * safe. Moving its declaration is not.
 */
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/motion.h"

/* The game level, 1..CORESAVE_LEVEL_NUM; the top level swaps in a harder second motion. */
#define GAME_LEVEL()   cCoreSave_getGameLevel(&D_00569B70)
#define AT_TOP_LEVEL() (GAME_LEVEL() == CORESAVE_LEVEL_NUM)

extern void InitRenderStruct_2A8608(void *a0, int a1, int a2, int a3, int t0, int t1);
extern void *Getplayer(void);
extern int irand(void);
extern int Rnd(void);
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern int Obj0000_IsSet_Field_15F4_Bit_1000_12C530(void *a0);
extern int func_0012C4F0(void *a0);
extern void Obj1D00_SetState_7_C_a1(void *self, int arg);
extern int Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(void *a0);
extern void SetOrientByType_26AF20(void *a0, int a1, unsigned int a2);
extern void cObjBase_addNullSpeed(void *a0, float a1);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float a1);
extern float Adjust_theta(float angle);
extern float Turn_dest(const float *from, float cur, const float *to, float max);

typedef signed char        s8;
typedef unsigned char      u8;
typedef signed short       s16;
typedef unsigned short     u16;
typedef signed int         s32;
typedef unsigned int       u32;
typedef signed long long   s64;
typedef unsigned long long u64;
typedef float              f32;
typedef double             f64;

__attribute__((section(".text.func_0021A538")))
void func_0021A538(cEm00 *self) {
    s32 var_t0; s32 var_t1;
    s32 var_a1_5;
    s32 var_s5;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 turnScale;
    s32 fx1;
    s32 fx2;
    void *child4;
    void *child5;
    void *child6;
    void *child7;
    void *child8;
    void *child9;
    s32 temp_a1_150;
    s32 fx3;
    s32 temp_a2_2;
    const float *from;
    s32 emNo1;
    s32 level;
    s32 temp_v0_168;
    s32 emNo2;
    u16 motSel;
    s32 emNo3;
    s32 temp_v1_100;
    s32 emNo4;
    s32 emNo5;
    u32 roll1;
    u32 roll2;
    u32 roll3;
    u32 roll4;
    u32 roll5;
    s32 roll6;
    u32 roll7;
    s32 roll8;
    u32 roll9;
    s32 slot1;
    s32 var_s0;
    s32 var_s6;
    s32 slot2;
    s32 slot3;
    s32 slot4;
    u16 temp_v1_103;
    u32 temp_a0_10;
    u32 temp_a0_3;
    u32 slot5;
    u32 slot6;
    u32 slot7;
    u32 slot8;
    u32 slot9;
    u32 slot10;
    u32 slot11;
    u32 slot12;
    u32 slot13;
    u32 slot14;
    u32 slot15;
    u32 slot16;
    u32 slot17;
    u32 slot18;
    u32 slot19;
    u32 slot20;
    u32 slot21;
    u32 slot22;
    u32 pick1;
    u32 pick2;
    u32 pick3;
    u32 pick4;
    u32 pick5;
    u32 pick6;
    u32 pick7;
    u32 pick8;
    u32 pick9;
    u32 pick10;
    u32 pick11;
    u32 temp_hi_5;
    u32 pick12;
    u32 pick13;
    u32 pick14;
    u32 pick15;
    u32 pick16;
    u32 temp_v0_63;
    u32 slot23;
    u32 slot24;
    u32 slot25;
    u32 var_s0_3;
    u8 temp_v0;
    s32 res1;
    s32 res2;
    s32 res3;
    s32 res4;
    s32 res5;
    s32 res6;
    s32 res7;
    s32 res8;
    s32 res9;
    void *player;
    s32 res10;
    s32 res11;
    s32 res12;
    s32 res13;
    s32 res14;
    s32 res15;
    s32 res16;
    s32 res17;
    s32 res18;
    s32 res19;
    s32 res20;
    s32 res21;
    s32 res22;
    s32 res23;
    s32 res24;
    s32 res25;
    s32 res26;
    s32 res27;
    s32 res28;
    s32 res29;
    s32 res30;
    s32 res31;
    s32 res32;
    s32 res33;
    s32 res34;
    s32 res35;
    s32 res36;
    s32 res37;
    s32 res38;
    s32 res39;
    s32 res40;
    s32 res41;
    s32 res42;
    s32 res43;
    s32 res44;
    s32 res45;
    s32 res46;
    s32 res47;
    s32 res48;
    s32 res49;
    s32 res50;
    s32 res51;
    s32 res52;
    s32 res53;
    s32 res54;
    s32 res55;
    s32 res56;
    s32 res57;
    s32 res58;
    s32 res59;
    s32 res60;
    s32 res61;
    s32 res62;
    s32 res63;
    s32 res64;
    s32 res65;
    s32 res66;
    s32 res67;
    s32 res68;
    s32 res69;
    s32 res70;
    s32 res71;
    s32 res72;
    s32 res73;
    s32 res74;
    s32 res75;
    s32 res76;
    s32 res77;
    s32 res78;
    s32 res79;
    s32 res80;
    s32 res81;
    s32 res82;
    s32 res83;
    s32 res84;
    s32 res85;
    s32 res86;
    s32 res87;
    s32 res88;
    s32 res89;
    s32 res90;
    s32 res91;
    s32 res92;
    s32 res93;
    s32 res94;
    s32 res95;
    s32 res96;
    s32 res97;
    s32 res98;
    s32 res99;
    s32 res100;
    s32 res101;
    s32 res102;
    s32 res103;
    s32 res104;
    s32 res105;
    s32 res106;
    s32 res107;
    s32 res108;
    s32 res109;
    s32 res110;
    s32 res111;
    s32 res112;
    s32 res113;
    s32 res114;
    s32 res115;
    s32 res116;
    s32 res117;
    s32 res118;
    s32 res119;
    s32 res120;
    s32 res121;
    s32 res122;
    s32 res123;
    s32 res124;
    s32 res125;
    s32 res126;
    s32 res127;
    s32 res128;
    s32 res129;
    s32 res130;
    s32 res131;
    s32 res132;
    s32 res133;
    s32 res134;
    s32 res135;
    s32 res136;
    s32 res137;
    s32 res138;
    s32 res139;
    s32 res140;
    s32 res141;
    s32 res142;
    s32 res143;
    s32 res144;
    s32 res145;
    s32 res146;
    s32 res147;
    s32 res148;
    s32 res149;
    s32 res150;
    s32 res151;
    s32 res152;
    s32 res153;
    s32 res154;
    s32 res155;
    s32 res156;
    s32 res157;
    s32 res158;
    s32 res159;
    s32 res160;
    s32 res161;
    s32 res162;
    s32 res163;
    s32 res164;
    s32 res165;
    s32 res166;
    s32 res167;
    s32 res168;
    s32 res169;
    s32 res170;
    s32 res171;
    s32 res172;
    s32 res173;
    s32 res174;
    s32 res175;
    s32 res176;
    s32 res177;
    s32 res178;
    s32 res179;
    s32 res180;
    s32 res181;
    s32 res182;
    s32 res183;
    s32 res184;
    s32 res185;
    s32 res186;
    s32 res187;
    s32 res188;
    s32 res189;
    s32 res190;
    s32 res191;
    s32 res192;
    s32 res193;
    s32 res194;
    s32 res195;
    s32 res196;
    s32 res197;
    s32 res198;
    s32 res199;
    s32 res200;
    s32 res201;
    s32 res202;
    s32 res203;
    s32 res204;
    s32 res205;
    s32 res206;
    s32 res207;
    s32 res208;
    s32 res209;
    s32 res210;
    s32 res211;
    s32 res212;
    s32 res213;
    s32 res214;
    s32 res215;
    s32 res216;
    s32 res217;
    s32 res218;
    s32 res219;
    s32 res220;
    s32 res221;
    s32 res222;
    s32 res223;
    s32 res224;
    s32 res225;
    s32 res226;
    s32 res227;
    s32 res228;
    s32 res229;
    s32 res230;
    s32 res231;
    s32 res232;
    s32 res233;
    s32 res234;
    s32 res235;
    s32 res236;
    s32 res237;
    s32 res238;
    s32 res239;
    s32 res240;
    s32 res241;
    s32 res242;
    s32 res243;
    s32 res244;
    s32 res245;
    s32 res246;
    s32 res247;
    s32 res248;
    s32 res249;
    s32 motB;
    s32 motA;

    var_s5 = 1;
    var_s6 = 0x4E2;
    player = Getplayer();
    self->unk186A = 2;
    self->emFlags2 |= 0x400;
    var_t0 = 0;
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    var_t1 = 0;
    if (self->emNo == 0x23B) {
        self->idleTimer = 60.0f;
    }
    temp_v0 = self->step;
    switch (temp_v0) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        self->unk1864 = 0;
        motSel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->timerB = 0;
        self->timerC = 0;
        self->timerA = 0xF;
        self->timer3 = 1.0f;
        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
        emNo3 = self->emNo;
        self->timer2 = 0.0f;
        self->unk60C = 0;
        switch (emNo3) {                    /* switch 2 */
        default:
            switch (GAME_LEVEL()) {
            case 1:
            default:
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                if (irand() & 1) {
                    {
                        s32 base = EM_RES(self);
                        motA = EM_RES_REC(base, 0x1AC);
                        motB = EM_RES_REC(base, 0x1B0);
                    }
                    if (AT_TOP_LEVEL()) {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1B4);
                    }
                } else {
                    {
                        s32 base = EM_RES(self);
                        motA = EM_RES_REC(base, 0x150);
                        motB = EM_RES_REC(base, 0x154);
                    }
                    if (AT_TOP_LEVEL()) {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x158);
                    }
                }
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                switch (irand() % 3U) {
                default:
                case 0:
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0, 0x37, -1, 0);
                    {
                        s32 base = EM_RES(self);
                        motA = EM_RES_REC(base, 0x12C);
                        motB = EM_RES_REC(base, 0x130);
                    }
                    if (AT_TOP_LEVEL()) {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x134);
                    }
                    break;
                case 1:
                    {
                        s32 base = EM_RES(self);
                        motA = EM_RES_REC(base, 0x150);
                        motB = EM_RES_REC(base, 0x154);
                    }
                    if (AT_TOP_LEVEL()) {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x158);
                    }
                    break;
                case 2:
                    {
                        s32 base = EM_RES(self);
                        motA = EM_RES_REC(base, 0x1AC);
                        motB = EM_RES_REC(base, 0x1B0);
                    }
                    if (AT_TOP_LEVEL()) {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1B4);
                    }
                    break;
                }
                break;
            }
            if ((self->emNo == 0x214) && (irand() & 1)) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0x11, 0x4E, -1, 0);
                res62 = EM_RES(self);
                motA = EM_RES_REC(res62, 0x1B18);
                motB = EM_RES_REC(res62, 0x1B1C);
                if (AT_TOP_LEVEL()) {
                    res244 = EM_RES(self);
                    motB = EM_RES_REC(res244, 0x1B20);
                }
            }
            if (irand() & 1) {
                emNo1 = self->emNo;
                self->timerA = 0x1E;
                temp_a0_10 = emNo1 - 0x200;
                if (temp_a0_10 < 0x3BU) {
                    switch (emNo1) {          /* switch 4 */
                    case 0x200:                     /* switch 4 */
                    case 0x227:                     /* switch 4 */
                        if (self->unk186B >= 5) {
                            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                            res63 = EM_RES(self);
                            motA = EM_RES_REC(res63, 0x21C);
                            motB = EM_RES_REC(res63, 0x220);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x224);
                                }
                            }
                        }
                        break;
                    case 0x201:                     /* switch 4 */
                    case 0x228:                     /* switch 4 */
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                        res64 = EM_RES(self);
                        motA = EM_RES_REC(res64, 0x22C);
                        motB = EM_RES_REC(res64, 0x230);
                        if (AT_TOP_LEVEL()) {
                            res245 = EM_RES(self);
                            motB = EM_RES_REC(res245, 0x234);
                        }
                        if ((self->unk186B >= 5) && (Rnd() & 1)) {
                            if (irand() & 1) {
                                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                                res65 = EM_RES(self);
                                motA = EM_RES_REC(res65, 0x21C);
                                motB = EM_RES_REC(res65, 0x220);
                                if (AT_TOP_LEVEL()) {
                                    {
                                        s32 base = EM_RES(self);
                                        motB = EM_RES_REC(base, 0x224);
                                    }
                                }
                            } else {
                                StoreMotionParamsBoth_2609A8(self, 0x14, 7, 0x37, -1, 0);
                                res66 = EM_RES(self);
                                motA = EM_RES_REC(res66, 0x1FC);
                                motB = EM_RES_REC(res66, 0x200);
                                if (AT_TOP_LEVEL()) {
                                    {
                                        s32 base = EM_RES(self);
                                        motB = EM_RES_REC(base, 0x204);
                                    }
                                }
                            }
                        }
                        break;
                    case 0x204:                     /* switch 4 */
                    case 0x23A:                     /* switch 4 */
                        pick8 = irand() % 5U;
                        switch (pick8) {       /* switch 5 */
                        default:                    /* switch 5 */
                        case 0:                     /* switch 5 */
                            StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                            res67 = EM_RES(self);
                            motA = EM_RES_REC(res67, 0x1DC);
                            motB = EM_RES_REC(res67, 0x1E0);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x1E4);
                                }
                            }
                            break;
                        case 1:                     /* switch 5 */
                            StoreMotionParamsBoth_2609A8(self, 0x14, 7, 0x37, -1, 0);
                            res68 = EM_RES(self);
                            motA = EM_RES_REC(res68, 0x1FC);
                            motB = EM_RES_REC(res68, 0x200);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x204);
                                }
                            }
                            break;
                        case 2:                     /* switch 5 */
                            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                            res69 = EM_RES(self);
                            motA = EM_RES_REC(res69, 0x20C);
                            motB = EM_RES_REC(res69, 0x210);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x214);
                                }
                            }
                            break;
                        case 3:                     /* switch 5 */
                            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                            res71 = EM_RES(self);
                            motA = EM_RES_REC(res71, 0x21C);
                            motB = EM_RES_REC(res71, 0x220);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x224);
                                }
                            }
                            break;
                        case 4:                     /* switch 5 */
                            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                            res72 = EM_RES(self);
                            motA = EM_RES_REC(res72, 0x22C);
                            motB = EM_RES_REC(res72, 0x230);
                            if (AT_TOP_LEVEL()) {
                                {
                                    s32 base = EM_RES(self);
                                    motB = EM_RES_REC(base, 0x234);
                                }
                            }
                            break;
                        }
                        break;
                    }
                }
            }
            if (self->playerDist > 2.89f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 1, 0x37, -1, 0);
                res73 = EM_RES(self);
                motA = EM_RES_REC(res73, 0x144);
                motB = EM_RES_REC(res73, 0x148);
                if (AT_TOP_LEVEL()) {
                    res246 = EM_RES(self);
                    motB = EM_RES_REC(res246, 0x14C);
                }
            }
            if (self->playerDist > 4.0f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                if (irand() & 1) {
                    res74 = EM_RES(self);
                    motA = EM_RES_REC(res74, 0x18C);
                    motB = EM_RES_REC(res74, 0x190);
                    if (AT_TOP_LEVEL()) {
                        res247 = EM_RES(self);
                        motB = EM_RES_REC(res247, 0x194);
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0, 0x37, -1, 0);
                    res75 = EM_RES(self);
                    motA = EM_RES_REC(res75, 0x19C);
                    motB = EM_RES_REC(res75, 0x1A0);
                    if (AT_TOP_LEVEL()) {
                        res248 = EM_RES(self);
                        motB = EM_RES_REC(res248, 0x1A4);
                    }
                    self->timerB = 1;
                }
                temp_v1_100 = self->emNo;
                switch (temp_v1_100) {              /* switch 6; irregular */
                case 0x227:                         /* switch 6 */
                    if (irand() & 1) {
                        res76 = EM_RES(self);
                        motA = EM_RES_REC(res76, 0x6B8);
                        motB = EM_RES_REC(res76, 0x6C0);
                        StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3F, -1, 0);
                        self->timerA = 0x32;
                        self->timer3 = 2.0f;
                    }
                    break;
                case 0x228:
                    temp_v1_100 = 0;
                    break;
                case 0x229:
                default:
                    break;
                }
            } else {
            }
            break;
        case 0x23B:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (irand() & 1) {
                {
                    s32 base = EM_RES(self);
                    motA = EM_RES_REC(base, 0x1AC);
                    motB = EM_RES_REC(base, 0x1B0);
                }
            } else {
                {
                    s32 base = EM_RES(self);
                    motA = EM_RES_REC(base, 0x150);
                    motB = EM_RES_REC(base, 0x154);
                }
            }
            if (self->playerDist > 2.89f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 1, 0x37, -1, 0);
                res116 = EM_RES(self);
                motA = EM_RES_REC(res116, 0x144);
                motB = EM_RES_REC(res116, 0x148);
            }
            if (self->playerDist > 4.0f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                if (irand() & 1) {
                    res138 = EM_RES(self);
                    slot3 = EM_RES_SLOT(res138, 0x18C);
                    slot23 = EM_RES_SLOT(res138, 0x190);
                    motA = slot3 + res138;
                    motB = slot23 + res138;
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0, 0x37, -1, 0);
                    res126 = EM_RES(self);
                    motA = EM_RES_REC(res126, 0x19C);
                    motB = EM_RES_REC(res126, 0x1A0);
                    self->timerB = 1;
                }
            }
            break;
        case 0x204:                             /* switch 2 */
            self->timerA = 0x1E;
            pick1 = irand() % 5U;
            switch (pick1) {                  /* switch 7 */
            default:                            /* switch 7 */
            case 0:                             /* switch 7 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                res149 = EM_RES(self);
                motA = EM_RES_REC(res149, 0x1DC);
                motB = EM_RES_REC(res149, 0x1E4);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1E4);
                    }
                }
                break;
            case 1:                             /* switch 7 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 7, 0x37, -1, 0);
                res160 = EM_RES(self);
                motA = EM_RES_REC(res160, 0x1FC);
                motB = EM_RES_REC(res160, 0x204);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x204);
                    }
                }
                break;
            case 2:                             /* switch 7 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res20 = EM_RES(self);
                motA = EM_RES_REC(res20, 0x20C);
                motB = EM_RES_REC(res20, 0x214);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x214);
                    }
                }
                break;
            case 3:                             /* switch 7 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res31 = EM_RES(self);
                motA = EM_RES_REC(res31, 0x21C);
                motB = EM_RES_REC(res31, 0x224);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x224);
                    }
                }
                break;
            case 4:                             /* switch 7 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res42 = EM_RES(self);
                motA = EM_RES_REC(res42, 0x22C);
                motB = EM_RES_REC(res42, 0x234);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x234);
                    }
                }
                break;
            }
            if (self->playerDist > 4.0f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                if (irand() & 1) {
                    res53 = EM_RES(self);
                    motA = EM_RES_REC(res53, 0x18C);
                    motB = EM_RES_REC(res53, 0x194);
                    if (AT_TOP_LEVEL()) {
                        res177 = EM_RES(self);
                        motB = EM_RES_REC(res177, 0x194);
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0, 0x37, -1, 0);
                    res61 = EM_RES(self);
                    motA = EM_RES_REC(res61, 0x19C);
                    motB = EM_RES_REC(res61, 0x1A4);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x1A4);
                        }
                    }
                    self->timerB = 1;
                }
            }
            break;
        case 0x202:                             /* switch 2 */
        case 0x203:                             /* switch 2 */
        case 0x216:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 2.89f) {
                pick9 = irand() % 3U;
                switch (pick9) {            /* switch 8; irregular */
                default:                        /* switch 8 */
                case 0:                         /* switch 8 */
                    if (GAME_LEVEL() >= 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                        res77 = EM_RES(self);
                        slot25 = EM_RES_SLOT(res77, 0x6F8);
                        motA = EM_RES_REC(res77, 0x6F4);
                        motB = slot25 + res77;
                        if (AT_TOP_LEVEL()) {
                            res196 = EM_RES(self);
                            motB = EM_RES_REC(res196, 0x6FC);
                        }
                        break;
                    } else {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                        res78 = EM_RES(self);
                        slot24 = EM_RES_SLOT(res78, 0x6A8);
                        motA = EM_RES_REC(res78, 0x6A4);
                        motB = slot24 + res78;
                        if (AT_TOP_LEVEL()) {
                            res186 = EM_RES(self);
                            motB = EM_RES_REC(res186, 0x6AC);
                        }
                        break;
                    }
                    break;
                case 1:                         /* switch 8 */
                    StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                    res70 = EM_RES(self);
                    slot24 = EM_RES_SLOT(res70, 0x6A4);
                    motB = EM_RES_REC(res70, 0x6A8);
                    motA = slot24 + res70;
                    if (AT_TOP_LEVEL()) {
                        res186 = EM_RES(self);
                        motB = EM_RES_REC(res186, 0x6AC);
                    }
                    break;
                case 2:                         /* switch 8 */
                    StoreMotionParamsBoth_2609A8(self, 0x3C, 2, 0x3E, -1, 0);
                    res79 = EM_RES(self);
                    self->timerA = 0x32;
                    motA = EM_RES_REC(res79, 0x6B0);
                    motB = EM_RES_REC(res79, 0x6B4);
                    break;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                pick10 = irand() % 3U;
                switch (pick10) {
                case 2:
                    switch (GAME_LEVEL()) {
                    case 1:
                    default:
block_125:
                        StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                        res81 = EM_RES(self);
                        motA = EM_RES_REC(res81, 0x69C);
                        motB = EM_RES_REC(res81, 0x6A0);
                        self->timerA = 0x32;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                        res80 = EM_RES(self);
                        motA = EM_RES_REC(res80, 0x6DC);
                        motB = EM_RES_REC(res80, 0x6E0);
                        if (AT_TOP_LEVEL()) {
                            res205 = EM_RES(self);
                            motB = EM_RES_REC(res205, 0x6E4);
                        }
                        self->timerA = 0xF;
                        break;
                    }
                    break;
                default:
                case 0:
                case 1:
                    goto block_125;
                }
                if (self->emNo == 0x216) {
                    if (irand() & 1) {
                        res82 = EM_RES(self);
                        motA = EM_RES_REC(res82, 0x6D0);
                        motB = EM_RES_REC(res82, 0x6D4);
                        if (AT_TOP_LEVEL()) {
                            res216 = EM_RES(self);
                            motB = EM_RES_REC(res216, 0x6D8);
                        }
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                        self->timerA = 0x8C;
                    }
                }
            }
            break;
        case 0x229:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 2.89f) {
                if (!(irand() & 1)) {
                    goto block_142;
                }
                StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                res83 = EM_RES(self);
                motA = EM_RES_REC(res83, 0x730);
                motB = EM_RES_REC(res83, 0x734);
                if (AT_TOP_LEVEL()) {
                    res227 = EM_RES(self);
                    motB = EM_RES_REC(res227, 0x738);
                }
            } else {
                if (!(irand() & 1)) {
                    goto block_147;
                }
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                {
                    s32 base = EM_RES(self);
                    motA = EM_RES_REC(base, 0x69C);
                    motB = EM_RES_REC(base, 0x6A0);
                }
                self->timerA = 0x32;
                break;
            }
            break;
        case 0x22A:                             /* switch 2 */
        case 0x24B:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 2.89f) {
block_142:
                StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x37, -1, 0);
                res84 = EM_RES(self);
                slot25 = EM_RES_SLOT(res84, 0x6F4);
                motB = EM_RES_REC(res84, 0x6F8);
                motA = slot25 + res84;
                if (AT_TOP_LEVEL()) {
                    res196 = EM_RES(self);
                    motB = EM_RES_REC(res196, 0x6FC);
                }
            } else {
                if (!(irand() & 1)) {
                    goto block_147;
                }
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                {
                    s32 base = EM_RES(self);
                    motA = EM_RES_REC(base, 0x69C);
                    motB = EM_RES_REC(base, 0x6A0);
                }
                self->timerA = 0x32;
                break;
block_147:
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res85 = EM_RES(self);
                motA = EM_RES_REC(res85, 0x6DC);
                motB = EM_RES_REC(res85, 0x6E0);
                if (AT_TOP_LEVEL()) {
                    res238 = EM_RES(self);
                    motB = EM_RES_REC(res238, 0x6E4);
                }
                self->timerA = 0xF;
                break;
            }
            break;
        case 0x213:                             /* switch 2 */
        case 0x217:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x3E, -1, 0);
            res86 = EM_RES(self);
            motA = EM_RES_REC(res86, 0x2F60);
            motB = EM_RES_REC(res86, 0x2F64);
            if (AT_TOP_LEVEL()) {
                fx2 = self->fx6;
                res249 = EM_RES(self);
                motB = EM_RES_REC(res249, 0x2F68);
                if (fx2 != 0) {
                    Obj1D00_SetState_7_C_a1(fx2, 1);
                }
            } else {
                fx2 = self->fx6;
                if (fx2 != 0) {
                    Obj1D00_SetState_7_C_a1(fx2, 0);
                }
            }
            break;
        case 0x242:                             /* switch 2 */
            if (!(irand() & 1)) {
                goto block_172;
            }
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            res87 = EM_RES(self);
            motA = EM_RES_REC(res87, 0x3604);
            motB = EM_RES_REC(res87, 0x3608);
            if (AT_TOP_LEVEL()) {
                s32 base = EM_RES(self);
                motB = EM_RES_REC(base, 0x360C);
            }
            self->timerA = 0x37;
            break;
        case 0x243:                             /* switch 2 */
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x37, -1, 0);
                res89 = EM_RES(self);
                motA = EM_RES_REC(res89, 0x3678);
                motB = EM_RES_REC(res89, 0x367C);
                if (AT_TOP_LEVEL()) {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x3680);
                }
                self->timerA = 0x20;
            } else if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res90 = EM_RES(self);
                motA = EM_RES_REC(res90, 0x3604);
                motB = EM_RES_REC(res90, 0x3608);
                if (AT_TOP_LEVEL()) {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x360C);
                }
                self->timerA = 0x37;
            } else {
                goto block_172;
            }
            break;
        case 0x244:                             /* switch 2 */
            if (irand() & 1) {
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 2, 0x4E, -1, 0);
                res91 = EM_RES(self);
                motA = EM_RES_REC(res91, 0x3684);
                motB = EM_RES_REC(res91, 0x3688);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x368C);
                    }
                }
                self->timerA = 0x3C;
            } else if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x37, -1, 0);
                res92 = EM_RES(self);
                motA = EM_RES_REC(res92, 0x366C);
                motB = EM_RES_REC(res92, 0x3670);
                if (AT_TOP_LEVEL()) {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x3674);
                }
                self->timerA = 0x37;
            } else {
block_172:
                Set_Fields_1884_1894_2609F8(self, 0x1E, 2, 0x3E, -1, 0);
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                res88 = EM_RES(self);
                motA = EM_RES_REC(res88, 0x365C);
                motB = EM_RES_REC(res88, 0x3660);
                if (AT_TOP_LEVEL()) {
                    res162 = EM_RES(self);
                    motB = EM_RES_REC(res162, 0x3664);
                }
                self->timerA = 0x50;
            }
            break;
        case 0x21A:                             /* switch 2 */
        case 0x21C:                             /* switch 2 */
        case 0x21D:                             /* switch 2 */
        case 0x21E:                             /* switch 2 */
        case 0x22C:                             /* switch 2 */
        case 0x22E:                             /* switch 2 */
        case 0x22F:                             /* switch 2 */
        case 0x248:                             /* switch 2 */
        case 0x249:                             /* switch 2 */
        case 0x24C:                             /* switch 2 */
        case 0x24E:                             /* switch 2 */
        case 0x25A:                             /* switch 2 */
            if (!(irand() & 3) && (self->weapon366 == 0)) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res93 = EM_RES(self);
                motA = EM_RES_REC(res93, 0x1134);
                motB = EM_RES_REC(res93, 0x1138);
                if (AT_TOP_LEVEL()) {
                    res163 = EM_RES(self);
                    motB = EM_RES_REC(res163, 0x113C);
                }
                self->timerA = 0xF;
                break;
            }
            var_s0 = 1;
            pick11 = irand() % 3U;
            switch (pick11) {                /* switch 9; irregular */
            default:                            /* switch 9 */
            case 0:                             /* switch 9 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res94 = EM_RES(self);
                motA = EM_RES_REC(res94, 0x114C);
                motB = EM_RES_REC(res94, 0x1150);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1154);
                    }
                }
                self->timerB = var_s0;
                self->timerA = 0x32;
                break;
            case 1:                             /* switch 9 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res95 = EM_RES(self);
                motA = EM_RES_REC(res95, 0x1158);
                motB = EM_RES_REC(res95, 0x115C);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1160);
                    }
                }
                self->timerB = var_s0;
                self->timerA = 0x32;
                break;
            case 2:                             /* switch 9 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res96 = EM_RES(self);
                motA = EM_RES_REC(res96, 0x1164);
                motB = EM_RES_REC(res96, 0x1168);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x116C);
                    }
                }
                self->timerB = var_s0;
                self->timerA = 0x32;
                break;
            }
            break;
        case 0x21B:                             /* switch 2 */
        case 0x22D:                             /* switch 2 */
            if ((irand() & 1) && (self->weapon366 == 0)) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res97 = EM_RES(self);
                motA = EM_RES_REC(res97, 0x1504);
                motB = EM_RES_REC(res97, 0x1508);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x150C);
                    }
                }
                self->timerA = 0x1E;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                res98 = EM_RES(self);
                motA = EM_RES_REC(res98, 0x114C);
                motB = EM_RES_REC(res98, 0x1150);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1154);
                    }
                }
                self->timerB = 1;
                self->timerA = 0x32;
            }
            break;
        case 0x225:                             /* switch 2 */
        case 0x24D:                             /* switch 2 */
            roll1 = irand() & 3;
            switch (roll1) {               /* switch 10; irregular */
            default:                            /* switch 10 */
            case 0:                             /* switch 10 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                res99 = EM_RES(self);
                motA = EM_RES_REC(res99, 0x3CC8);
                motB = EM_RES_REC(res99, 0x3CCC);
                if (AT_TOP_LEVEL()) {
                    res164 = EM_RES(self);
                    motB = EM_RES_REC(res164, 0x3CD0);
                }
                self->timerA = 0x23;
                break;
            case 1:                             /* switch 10 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                res100 = EM_RES(self);
                motA = EM_RES_REC(res100, 0x3CD4);
                motB = EM_RES_REC(res100, 0x3CD8);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3CDC);
                    }
                }
                self->timerA = 0x3C;
                break;
            case 2:                             /* switch 10 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0xf0);
                res101 = EM_RES(self);
                motA = EM_RES_REC(res101, 0x3D10);
                motB = EM_RES_REC(res101, 0x3D14);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3D18);
                    }
                }
                self->timerA = 0x14;
                break;
            case 3:                             /* switch 10 */
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x3E, 0, 0xf0);
                res102 = EM_RES(self);
                motA = EM_RES_REC(res102, 0x3D1C);
                motB = EM_RES_REC(res102, 0x3D20);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3D24);
                    }
                }
                self->timerA = 0x14;
                break;
            }
            break;
        case 0x252:                             /* switch 2 */
            roll2 = irand() & 3;
            switch (roll2) {               /* switch 11; irregular */
            default:                            /* switch 11 */
            case 0:                             /* switch 11 */
                var_t1 = (s32)self->weapon369;
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x3E, -1, 0);
                var_s6 = 0xAA;
                res104 = EM_RES(self);
                var_t0 = 2;
                var_s5 = 0xD;
                motA = EM_RES_REC(res104, 0x2534);
                motB = EM_RES_REC(res104, 0x2538);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 0xE;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x253C);
                    }
                }
                self->timerA = 0x32;
                break;
            case 1:                             /* switch 11 */
                var_t1 = (s32)self->weapon369;
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x3E, -1, 0);
                var_s6 = 0xAA;
                res103 = EM_RES(self);
                var_t0 = 2;
                var_s5 = 0xF;
                motA = EM_RES_REC(res103, 0x2540);
                motB = EM_RES_REC(res103, 0x2544);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 0x10;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2548);
                    }
                }
                self->timerA = 0x32;
                break;
            case 2:                             /* switch 11 */
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x3E, -1, 0);
                res105 = EM_RES(self);
                motA = EM_RES_REC(res105, 0x2570);
                motB = EM_RES_REC(res105, 0x2574);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2578);
                    }
                }
                self->timerA = 0x32;
                break;
            case 3:                             /* switch 11 */
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x3E, -1, 0);
                res106 = EM_RES(self);
                motA = EM_RES_REC(res106, 0x2564);
                motB = EM_RES_REC(res106, 0x2568);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x256C);
                    }
                }
                self->timerA = 0x32;
                break;
            }
            if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(player) != 0) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 5, 3, 0x37, -1, 0);
                    res107 = EM_RES(self);
                    var_a1_5 = 0x32;
                    slot1 = EM_RES_SLOT(res107, 0x257C);
                    slot4 = EM_RES_SLOT(res107, 0x2580);
                } else {
                    StoreMotionParamsBoth_2609A8(self, 5, 3, 0x37, -1, 0);
                    res107 = EM_RES(self);
                    var_a1_5 = 0x32;
                    slot1 = EM_RES_SLOT(res107, 0x2584);
                    slot4 = EM_RES_SLOT(res107, 0x2588);
                }
                self->timerA = var_a1_5;
                motB = slot4 + res107;
                motA = slot1 + res107;
                self->timerB = 0;
            }
            break;
        case 0x207:                             /* switch 2 */
            if (irand() & 3) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 8, 0x37, -1, 0);
                res108 = EM_RES(self);
                motA = EM_RES_REC(res108, 0x1610);
                motB = EM_RES_REC(res108, 0x1614);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1618);
                    }
                }
                self->timerA = 0x3C;
                break;
            }
        case 0x205:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xff);
            {
                s32 base = EM_RES(self);
                motA = EM_RES_REC(base, 0x15DC);
                motB = EM_RES_REC(base, 0x15E0);
            }
            self->timerA = 0xF;
            break;
        case 0x241:                             /* switch 2 */
            pick16 = irand() % 3U;
            if (func_0012C4F0(player) != 0) {
                temp_a0_3 = 2;
            } else {
                temp_a0_3 = pick16;
            }
            switch (temp_a0_3) {                /* switch 12; irregular */
            default:                            /* switch 12 */
            case 0:                             /* switch 12 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                res110 = EM_RES(self);
                motA = EM_RES_REC(res110, 0x3A40);
                motB = EM_RES_REC(res110, 0x3A44);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3A48);
                    }
                }
                self->timerA = 0x19;
                break;
            case 1:                             /* switch 12 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3C, -1, 0);
                res109 = EM_RES(self);
                motA = EM_RES_REC(res109, 0x3A4C);
                motB = EM_RES_REC(res109, 0x3A50);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3A54);
                    }
                }
                self->timerA = 0x14;
                break;
            case 2:                             /* switch 12 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res111 = EM_RES(self);
                motA = EM_RES_REC(res111, 0x3A58);
                motB = EM_RES_REC(res111, 0x3A5C);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3A60);
                    }
                }
                self->timerA = 0x14;
                break;
            }
            break;
        case 0x224:                             /* switch 2 */
            if (self->stepArg == 0) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x37, 0, 0xff);
                    res112 = EM_RES(self);
                    motA = EM_RES_REC(res112, 0x18C4);
                    motB = EM_RES_REC(res112, 0x18C8);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x18CC);
                        }
                    }
                    self->timerA = 0x14;
                    break;
                }
                StoreMotionParamsBoth_2609A8(self, 0x14, 8, 0x37, -1, 0);
                res113 = EM_RES(self);
                motA = EM_RES_REC(res113, 0x1610);
                motB = EM_RES_REC(res113, 0x1614);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1618);
                    }
                }
                self->timerA = 0x3C;
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x37, 0, 0xff);
            res114 = EM_RES(self);
            motA = EM_RES_REC(res114, 0x18D0);
            motB = EM_RES_REC(res114, 0x18D4);
            if (AT_TOP_LEVEL()) {
                {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x18D8);
                }
            }
            self->timerA = 0x14;
            break;
        case 0x206:                             /* switch 2 */
            if (self->playerDist < 4.0f) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                    res115 = EM_RES(self);
                    motA = EM_RES_REC(res115, 0x1860);
                    motB = EM_RES_REC(res115, 0x1864);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x1868);
                        }
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, 0, 0xf0);
                    res117 = EM_RES(self);
                    motA = EM_RES_REC(res117, 0x1878);
                    motB = EM_RES_REC(res117, 0x187C);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x1880);
                        }
                    }
                }
                self->timerA = 0xD;
            } else if (irand() & 1) {
                StoreMotionParams_2609E0(self, 0xF, 5, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 0xF, 4, 0x37, 0, 0xf0);
                res118 = EM_RES(self);
                motA = EM_RES_REC(res118, 0x1884);
                motB = EM_RES_REC(res118, 0x1888);
                if (AT_TOP_LEVEL()) {
                    res165 = EM_RES(self);
                    motB = EM_RES_REC(res165, 0x188C);
                }
                self->timerA = 0x1C;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, 0, 0xf0);
                res119 = EM_RES(self);
                motA = EM_RES_REC(res119, 0x186C);
                motB = EM_RES_REC(res119, 0x1870);
                if (AT_TOP_LEVEL()) {
                    res166 = EM_RES(self);
                    motB = EM_RES_REC(res166, 0x1874);
                }
                self->timerA = 0xF;
                break;
            }
            break;
        case 0x209:                             /* switch 2 */
            var_s6 = 0x61;
            var_t1 = (s32)self->weapon375;
            temp_v0_63 = irand();
            var_t0 = 2;
            temp_hi_5 = temp_v0_63 % 5U;
            switch (temp_hi_5) {                /* switch 13 */
            default:                            /* switch 13 */
            case 0:                             /* switch 13 */
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x16, 0x37, 0, 0xf0);
                res120 = EM_RES(self);
                motA = EM_RES_REC(res120, 0x347C);
                motB = EM_RES_REC(res120, 0x3480);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 2;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3484);
                    }
                } else {
                    var_s5 = 1;
                }
                self->timerA = 0x14;
                break;
            case 1:                             /* switch 13 */
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x16, 0x37, 0, 0xf0);
                res121 = EM_RES(self);
                motA = EM_RES_REC(res121, 0x3488);
                motB = EM_RES_REC(res121, 0x348C);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 4;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3490);
                    }
                } else {
                    var_s5 = 3;
                }
                self->timerA = 0x14;
                break;
            case 2:                             /* switch 13 */
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x16, 0x44, 0, 0xf0);
                res122 = EM_RES(self);
                motA = EM_RES_REC(res122, 0x3494);
                motB = EM_RES_REC(res122, 0x3498);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 6;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x349C);
                    }
                } else {
                    var_s5 = 5;
                }
                self->timerA = 0x14;
                break;
            case 3:                             /* switch 13 */
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x17, 0x44, 0, 0xf0);
                res123 = EM_RES(self);
                motA = EM_RES_REC(res123, 0x34AC);
                motB = EM_RES_REC(res123, 0x34B0);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 0xA;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x34B4);
                    }
                } else {
                    var_s5 = 9;
                }
                self->timerA = 0x14;
                break;
            case 4:                             /* switch 13 */
                StoreMotionParams_2609E0(self, 0x1E, 0x16, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 0x32, 0x16, 0x44, 0, 0xf0);
                res124 = EM_RES(self);
                motA = EM_RES_REC(res124, 0x34DC);
                motB = EM_RES_REC(res124, 0x34E0);
                if (AT_TOP_LEVEL()) {
                    res167 = EM_RES(self);
                    var_s5 = 0x12;
                    motB = EM_RES_REC(res167, 0x34E4);
                } else {
                    var_s5 = 0x11;
                }
                self->timerA = 0x4B;
                self->timer2 = 75.0f;
                break;
            }
            break;
        case 0x21F:                             /* switch 2 */
            var_s6 = 0x77;
            var_s5 = 3;
            var_t0 = 2;
            var_t1 = (s32)self->weapon375;
            if (self->emFlags2 & 0x100000) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0x1A, 0x37, 0, 0xf0);
                res125 = EM_RES(self);
                motA = EM_RES_REC(res125, 0x35AC);
                motB = EM_RES_REC(res125, 0x35B0);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 0x1A;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x35B4);
                    }
                } else {
                    var_s5 = 0x19;
                }
                self->timerA = 0x14;
                break;
            }
            roll3 = irand() & 3;
            switch (roll3) {
            default:
            case 0:
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x16, 0x37, 0, 0xf0);
                res129 = EM_RES(self);
                motA = EM_RES_REC(res129, 0x3514);
                motB = EM_RES_REC(res129, 0x3518);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x351C);
                    }
                } else {
                    var_s5 = 2;
                }
                self->timerA = 0x14;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x16, 0x37, 0, 0xf0);
                res130 = EM_RES(self);
                motA = EM_RES_REC(res130, 0x3520);
                motB = EM_RES_REC(res130, 0x3524);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 5;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3528);
                    }
                } else {
                    var_s5 = 4;
                }
                self->timerA = 0x14;
                break;
            case 2:
                StoreMotionParams_2609E0(self, 0x23, 0x16, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 0x23, 0x1A, 0x37, 0, 0xf0);
                res128 = EM_RES(self);
                motA = EM_RES_REC(res128, 0x352C);
                motB = EM_RES_REC(res128, 0x3530);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 7;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3534);
                    }
                } else {
                    var_s5 = 6;
                }
                self->timerA = 0x28;
                break;
            case 3:
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x28, 0x1A, 0x37, 0, 0xf0);
                res127 = EM_RES(self);
                motA = EM_RES_REC(res127, 0x3564);
                motB = EM_RES_REC(res127, 0x3568);
                if (AT_TOP_LEVEL()) {
                    var_s5 = 0x10;
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x356C);
                    }
                } else {
                    var_s5 = 0xF;
                }
                self->timerA = 0x28;
                break;
            }
            break;
        case 0x208:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            res131 = EM_RES(self);
            fx3 = self->fx4;
            motA = EM_RES_REC(res131, 0x15DC);
            motB = EM_RES_REC(res131, 0x15E0);
            self->timerA = 0xF;
            if (fx3 != 0) {
                if (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(fx3) == 0) {
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                    res132 = EM_RES(self);
                    motA = EM_RES_REC(res132, 0x1E70);
                    motB = EM_RES_REC(res132, 0x1E74);
                    if (AT_TOP_LEVEL()) {
                        res168 = EM_RES(self);
                        motB = EM_RES_REC(res168, 0x1E78);
                    }
                    SetOrientByType_26AF20(self, self->fx4, 1);
                }
            }
            self->timerA = 0xF;
            break;
        case 0x20F:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 2, 2, 0x37, -1, 0);
            res133 = EM_RES(self);
            motA = EM_RES_REC(res133, 0xDB0);
            motB = EM_RES_REC(res133, 0xDB4);
            if (AT_TOP_LEVEL()) {
                res169 = EM_RES(self);
                motB = EM_RES_REC(res169, 0xDB8);
            }
            break;
        case 0x210:                             /* switch 2 */
        case 0x211:                             /* switch 2 */
        case 0x226:                             /* switch 2 */
            if (self->playerDist < 4.0f) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 2, 0x37, 0, 0xf0);
                    res135 = EM_RES(self);
                    motA = EM_RES_REC(res135, 0xE24);
                    motB = EM_RES_REC(res135, 0xE28);
                    if (AT_TOP_LEVEL()) {
                        res170 = EM_RES(self);
                        motB = EM_RES_REC(res170, 0xE2C);
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 2, 0x37, 0, 0xf0);
                    res136 = EM_RES(self);
                    motA = EM_RES_REC(res136, 0xE30);
                    motB = EM_RES_REC(res136, 0xE34);
                    if (AT_TOP_LEVEL()) {
                        res171 = EM_RES(self);
                        motB = EM_RES_REC(res171, 0xE38);
                    }
                }
            } else if (irand() & 1) {
                StoreMotionParams_2609E0(self, 5, 0, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 5, 2, 0x37, 0, 0xf0);
                res137 = EM_RES(self);
                motA = EM_RES_REC(res137, 0xE00);
                motB = EM_RES_REC(res137, 0xE04);
                if (AT_TOP_LEVEL()) {
                    res172 = EM_RES(self);
                    motB = EM_RES_REC(res172, 0xE08);
                }
            } else {
                StoreMotionParams_2609E0(self, 5, 0, 0x37, 0, 0xf0);
                Set_Fields_1884_1894_2609F8(self, 5, 2, 0x37, 0, 0xf0);
                res139 = EM_RES(self);
                motA = EM_RES_REC(res139, 0xDF4);
                motB = EM_RES_REC(res139, 0xDF8);
                if (AT_TOP_LEVEL()) {
                    res173 = EM_RES(self);
                    motB = EM_RES_REC(res173, 0xDFC);
                }
            }
            break;
        case 0x270:                             /* switch 2 */
        case 0x271:                             /* switch 2 */
        case 0x272:                             /* switch 2 */
        case 0x273:                             /* switch 2 */
        case 0x274:                             /* switch 2 */
            if ((irand() & 1) || (self->unk186B == 3)) {
                StoreMotionParamsBoth_2609A8(self, 5, 2, 0x37, 1, 0x20);
                res134 = EM_RES(self);
                motA = EM_RES_REC(res134, 0xDB0);
                motB = EM_RES_REC(res134, 0xDB4);
                if (AT_TOP_LEVEL()) {
                    res169 = EM_RES(self);
                    motB = EM_RES_REC(res169, 0xDB8);
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 2, 0x38, 0, 0x112);
                res140 = EM_RES(self);
                motA = EM_RES_REC(res140, 0x2218);
                motB = EM_RES_REC(res140, 0x221C);
                if (AT_TOP_LEVEL()) {
                    res174 = EM_RES(self);
                    motB = EM_RES_REC(res174, 0x2220);
                }
            }
            break;
        case 0x20A:                             /* switch 2 */
        case 0x20D:                             /* switch 2 */
        case 0x245:                             /* switch 2 */
        case 0x247:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 2.89f) {
                roll4 = irand() & 3;
                switch (roll4) {           /* switch 14; irregular */
                default:                        /* switch 14 */
                case 0:                         /* switch 14 */
                    StoreMotionParamsBoth_2609A8(self, 0xF, 2, 0x3E, -1, 0);
                    res141 = EM_RES(self);
                    motA = EM_RES_REC(res141, 0x93C);
                    motB = EM_RES_REC(res141, 0x940);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x944);
                        }
                    }
                    break;
                case 1:                         /* switch 14 */
                    res175 = EM_RES(self);
                    slot9 = EM_RES_SLOT(res175, 0x8D8);
                    motA = slot9 + res175;
                    motB = EM_RES_REC(res175, 0x8DC);
                    if (AT_TOP_LEVEL()) {
                        res176 = EM_RES(self);
                        motB = EM_RES_REC(res176, 0x8E0);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3C, 0, 0xf6);
                    break;
                case 2:                         /* switch 14 */
                    StoreMotionParamsBoth_2609A8(self, 0xF, 2, 0x37, -1, 0);
                    res142 = EM_RES(self);
                    motA = EM_RES_REC(res142, 0x918);
                    motB = EM_RES_REC(res142, 0x91C);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x920);
                        }
                    }
                    break;
                case 3:                         /* switch 14 */
                    res178 = EM_RES(self);
                    slot10 = EM_RES_SLOT(res178, 0x8CC);
                    motA = slot10 + res178;
                    motB = EM_RES_REC(res178, 0x8D0);
                    if (AT_TOP_LEVEL()) {
                        res179 = EM_RES(self);
                        motB = EM_RES_REC(res179, 0x8D4);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    break;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                roll5 = irand() & 3;
                switch (roll5) {           /* switch 15; irregular */
                default:                        /* switch 15 */
                case 0:                         /* switch 15 */
                    res144 = EM_RES(self);
                    motA = EM_RES_REC(res144, 0x8CC);
                    motB = EM_RES_REC(res144, 0x8D0);
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x8D4);
                        }
                    }
                    break;
                case 1:                         /* switch 15 */
                    res143 = EM_RES(self);
                    motA = EM_RES_REC(res143, 0x8CC);
                    motB = EM_RES_REC(res143, 0x8D0);
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x8D4);
                        }
                    }
                    break;
                case 2:                         /* switch 15 */
                    res180 = EM_RES(self);
                    slot11 = EM_RES_SLOT(res180, 0x924);
                    motA = slot11 + res180;
                    motB = EM_RES_REC(res180, 0x928);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x92C);
                        }
                    }
                    break;
                case 3:                         /* switch 15 */
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0xC, 0x37, -1, 0);
                    res145 = EM_RES(self);
                    motA = EM_RES_REC(res145, 0x930);
                    motB = EM_RES_REC(res145, 0x934);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x938);
                        }
                    }
                    break;
                }
            }
            if (self->stepArg == 1) {
                var_s6 = 0x4E2;
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0xF, 2, 0x3E, -1, 0);
                    res146 = EM_RES(self);
                    motA = EM_RES_REC(res146, 0x93C);
                    motB = EM_RES_REC(res146, 0x940);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x944);
                        }
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    res147 = EM_RES(self);
                    motA = EM_RES_REC(res147, 0x8CC);
                    motB = EM_RES_REC(res147, 0x8D0);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x8D4);
                        }
                    }
                }
            }
            if ((self->unk760 > 0.5235988f) && ((irand() % 3U) == 0)) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0xf6);
                res148 = EM_RES(self);
                motA = EM_RES_REC(res148, 0x8F0);
                motB = EM_RES_REC(res148, 0x8F4);
                if (AT_TOP_LEVEL()) {
                    res181 = EM_RES(self);
                    motB = EM_RES_REC(res181, 0x8F8);
                }
            }
            if (GAME_LEVEL() >= 2) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    slot12 = EM_RES_SLOT(EM_RES(self), 0x8E8);
                    motA = EM_RES_REC(EM_RES(self), 0x8E4);
                    motB = slot12 + EM_RES(self);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x8EC);
                        }
                    }
                    self->timerB = 1;
                    break;
                }
            }
            break;
        case 0x218:                             /* switch 2 */
        case 0x246:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 6.25f) {
                roll6 = irand() & 1;
                switch (roll6) {           /* switch 16; irregular */
                default:                        /* switch 16 */
                case 1:                         /* switch 16 */
                    res184 = EM_RES(self);
                    slot14 = EM_RES_SLOT(res184, 0xCC8);
                    motA = slot14 + res184;
                    motB = EM_RES_REC(res184, 0xCCC);
                    if (AT_TOP_LEVEL()) {
                        res185 = EM_RES(self);
                        motB = EM_RES_REC(res185, 0xCD0);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                    break;
                case 2:                         /* switch 16 */
                    res182 = EM_RES(self);
                    slot13 = EM_RES_SLOT(res182, 0x3B54);
                    motA = slot13 + res182;
                    motB = EM_RES_REC(res182, 0x3B58);
                    if (AT_TOP_LEVEL()) {
                        res183 = EM_RES(self);
                        motB = EM_RES_REC(res183, 0x3B5C);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 3, 0x3E, -1, 0);
                    break;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res150 = EM_RES(self);
                motA = EM_RES_REC(res150, 0x908);
                motB = EM_RES_REC(res150, 0x90C);
                if (AT_TOP_LEVEL()) {
                    res187 = EM_RES(self);
                    motB = EM_RES_REC(res187, 0x910);
                }
            }
            if (((GAME_LEVEL() >= 2) && (irand() & 1)) || (self->stepArg != 0)) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x29, 0x3E, 0, 0xf6);
                res151 = EM_RES(self);
                motA = EM_RES_REC(res151, 0x3B48);
                motB = EM_RES_REC(res151, 0x3B4C);
                if (AT_TOP_LEVEL()) {
                    res188 = EM_RES(self);
                    motB = EM_RES_REC(res188, 0x3B50);
                }
            }
            break;
        case 0x278:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 6.25f) {
                pick12 = irand() % 3U;
                switch (pick12) {            /* switch 17; irregular */
                default:                        /* switch 17 */
                case 0:                         /* switch 17 */
                    res193 = EM_RES(self);
                    slot17 = EM_RES_SLOT(res193, 0x93C);
                    motA = slot17 + res193;
                    motB = EM_RES_REC(res193, 0x940);
                    if (AT_TOP_LEVEL()) {
                        res194 = EM_RES(self);
                        motB = EM_RES_REC(res194, 0x944);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 2, 0x3E, -1, 0);
                    break;
                case 1:                         /* switch 17 */
                    res189 = EM_RES(self);
                    slot15 = EM_RES_SLOT(res189, 0x8CC);
                    motA = slot15 + res189;
                    motB = EM_RES_REC(res189, 0x8D0);
                    if (AT_TOP_LEVEL()) {
                        res190 = EM_RES(self);
                        motB = EM_RES_REC(res190, 0x8D4);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, 0, 0xf6);
                    break;
                case 2:                         /* switch 17 */
                    res191 = EM_RES(self);
                    slot16 = EM_RES_SLOT(res191, 0xCC8);
                    motA = slot16 + res191;
                    motB = EM_RES_REC(res191, 0xCCC);
                    if (AT_TOP_LEVEL()) {
                        res192 = EM_RES(self);
                        motB = EM_RES_REC(res192, 0xCD0);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                    break;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                roll7 = irand() & 1;
                switch (roll7) {
                default:
                case 0:
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                    res152 = EM_RES(self);
                    motA = EM_RES_REC(res152, 0x908);
                    motB = EM_RES_REC(res152, 0x90C);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x910);
                        }
                    }
                    break;
                case 1:
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0xC, 0x3E, -1, 0);
                    res153 = EM_RES(self);
                    motA = EM_RES_REC(res153, 0x930);
                    motB = EM_RES_REC(res153, 0x934);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x938);
                        }
                    }
                    break;
                }
            }
            if (((GAME_LEVEL() >= 2) && (irand() & 1)) || (self->stepArg != 0)) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf6);
                    slot12 = EM_RES_SLOT(EM_RES(self), 0x8E8);
                    motA = EM_RES_REC(EM_RES(self), 0x8E4);
                    motB = slot12 + EM_RES(self);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x8EC);
                        }
                    }
                    self->timerB = 1;
                    break;
                }
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x29, 0x3E, 0, 0xf6);
                res154 = EM_RES(self);
                motA = EM_RES_REC(res154, 0x200C);
                motB = EM_RES_REC(res154, 0x2010);
                if (AT_TOP_LEVEL()) {
                    res195 = EM_RES(self);
                    motB = EM_RES_REC(res195, 0x2014);
                }
            }
            break;
        case 0x279:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
            if (self->playerDist < 6.25f) {
                roll8 = irand() & 1;
                switch (roll8) {           /* switch 18; irregular */
                default:                        /* switch 18 */
                case 0:                         /* switch 18 */
                    res199 = EM_RES(self);
                    slot19 = EM_RES_SLOT(res199, 0x2018);
                    motA = slot19 + res199;
                    motB = EM_RES_REC(res199, 0x201C);
                    if (AT_TOP_LEVEL()) {
                        res200 = EM_RES(self);
                        motB = EM_RES_REC(res200, 0x2020);
                    }
                    StoreMotionParams_2609E0(self, 0x1E, 0, 0x37, 0, 0xf6);
                    Set_Fields_1884_1894_2609F8(self, 0x1E, 0, 0x3E, 0, 0xf6);
                    break;
                case 1:                         /* switch 18 */
                    res197 = EM_RES(self);
                    slot18 = EM_RES_SLOT(res197, 0xCC8);
                    motA = slot18 + res197;
                    motB = EM_RES_REC(res197, 0xCD0);
                    if (AT_TOP_LEVEL()) {
                        res198 = EM_RES(self);
                        motB = EM_RES_REC(res198, 0xCD4);
                    }
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                    break;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res155 = EM_RES(self);
                motA = EM_RES_REC(res155, 0x908);
                motB = EM_RES_REC(res155, 0x910);
                if (AT_TOP_LEVEL()) {
                    res201 = EM_RES(self);
                    motB = EM_RES_REC(res201, 0x914);
                }
            }
            break;
        case 0x20B:                             /* switch 2 */
            if (self->playerDist < 2.89f) {
                var_s0 = irand() & 1;
                switch ((u32) var_s0) {
                default:
                case 0:
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0x111);
                    res156 = EM_RES(self);
                    motA = EM_RES_REC(res156, 0x1DB4);
                    motB = EM_RES_REC(res156, 0x1DB8);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x1DBC);
                        }
                    }
                    self->timerA = 0x19;
                    break;
                case 1:
                    StoreMotionParamsBoth_2609A8(self, 0xA, 0, 0x37, 0, 0x111);
                    res157 = EM_RES(self);
                    motA = EM_RES_REC(res157, 0x1DFC);
                    motB = EM_RES_REC(res157, 0x1E00);
                    if (AT_TOP_LEVEL()) {
                        res202 = EM_RES(self);
                        motB = EM_RES_REC(res202, 0x1E04);
                    }
                    self->timerB = var_s0;
                    self->timerA = 0x28;
                    break;
                }
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3C, 0, 0x111);
            res158 = EM_RES(self);
            motA = EM_RES_REC(res158, 0x1E08);
            motB = EM_RES_REC(res158, 0x1E0C);
            if (AT_TOP_LEVEL()) {
                res203 = EM_RES(self);
                motB = EM_RES_REC(res203, 0x1E10);
            }
            self->timerA = 0x2D;
            break;
        case 0x20C:                             /* switch 2 */
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0xA, 0, 0x3D, 0, 0xf0);
                res159 = EM_RES(self);
                motA = EM_RES_REC(res159, 0x1F00);
                motB = EM_RES_REC(res159, 0x1F04);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1F08);
                    }
                }
                self->timerB = 1;
                self->timerA = 0x32;
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
            res10 = EM_RES(self);
            motA = EM_RES_REC(res10, 0x1EF0);
            motB = EM_RES_REC(res10, 0x1EF4);
            if (AT_TOP_LEVEL()) {
                {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x1EF8);
                }
            }
            self->timerA = 0x14;
            break;
        case 0x24F:                             /* switch 2 */
            var_s0 = 1;
            pick13 = irand() % 3U;
            switch (pick13) {                /* switch 19; irregular */
            default:                            /* switch 19 */
            case 0:                             /* switch 19 */
                StoreMotionParamsBoth_2609A8(self, 0xA, 0, 0x3D, 0, 0xf0);
                res11 = EM_RES(self);
                motA = EM_RES_REC(res11, 0x1F00);
                motB = EM_RES_REC(res11, 0x1F04);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1F08);
                    }
                }
                self->timerB = var_s0;
                self->timerA = 0x32;
                break;
            case 1:                             /* switch 19 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                res12 = EM_RES(self);
                motA = EM_RES_REC(res12, 0x1EF0);
                motB = EM_RES_REC(res12, 0x1EF4);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1EF8);
                    }
                }
                self->timerA = 0x14;
                break;
            case 2:                             /* switch 19 */
                StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, 0, 0xf0);
                res13 = EM_RES(self);
                motA = EM_RES_REC(res13, 0x1F4C);
                motB = EM_RES_REC(res13, 0x1F50);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x1F54);
                    }
                }
                self->timerA = 0x3C;
                break;
            }
            break;
        case 0x20E:                             /* switch 2 */
            pick14 = irand() % 3U;
            switch (pick14) {                /* switch 20; irregular */
            default:                            /* switch 20 */
            case 0:                             /* switch 20 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                res15 = EM_RES(self);
                motA = EM_RES_REC(res15, 0x2FD4);
                motB = EM_RES_REC(res15, 0x2FD8);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2FDC);
                    }
                }
                self->timerA = 0x14;
                break;
            case 1:                             /* switch 20 */
                StoreMotionParams_2609E0(self, 0xA, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 2, 0x3E, -1, 0);
                res14 = EM_RES(self);
                motA = EM_RES_REC(res14, 0x2FE0);
                motB = EM_RES_REC(res14, 0x2FE4);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2FE8);
                    }
                }
                self->timerA = 0x1E;
                break;
            case 2:                             /* switch 20 */
                StoreMotionParams_2609E0(self, 0x14, 2, 0x3E, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 2, 0x3E, -1, 0);
                res16 = EM_RES(self);
                motA = EM_RES_REC(res16, 0x3000);
                motB = EM_RES_REC(res16, 0x3004);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x3008);
                    }
                }
                self->timerA = 0x32;
                break;
            }
            break;
        case 0x250:                             /* switch 2 */
        case 0x251:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x37, 1, 0x28);
            roll9 = irand() & 3;
            switch (roll9) {               /* switch 21; irregular */
            default:                            /* switch 21 */
            case 0:                             /* switch 21 */
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3E, 1, 0x28);
                res17 = EM_RES(self);
                motA = EM_RES_REC(res17, 0x1974);
                if (irand() & 1) {
                    res204 = EM_RES(self);
                    motB = EM_RES_REC(res204, 0x197C);
                } else {
                    res204 = EM_RES(self);
                    motB = EM_RES_REC(res204, 0x1980);
                }
                break;
            case 1:                             /* switch 21 */
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3E, 1, 0x28);
                res18 = EM_RES(self);
                motA = EM_RES_REC(res18, 0x19D0);
                if (irand() & 1) {
                    res206 = EM_RES(self);
                    motB = EM_RES_REC(res206, 0x19D4);
                } else {
                    res206 = EM_RES(self);
                    motB = EM_RES_REC(res206, 0x19DC);
                }
                break;
            case 2:                             /* switch 21 */
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3E, 1, 0x28);
                res19 = EM_RES(self);
                motA = EM_RES_REC(res19, 0x19E0);
                motB = EM_RES_REC(res19, 0x19E4);
                break;
            case 3:                             /* switch 21 */
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3C, 1, 0x28);
                res21 = EM_RES(self);
                motA = EM_RES_REC(res21, 0x924);
                motB = EM_RES_REC(res21, 0x928);
                if (AT_TOP_LEVEL()) {
                    slot2 = EM_RES_SLOT(EM_RES(self), 0x92C);
                    motB = slot2 + EM_RES(self);
                    break;
                }
                break;
            }
            if ((GAME_LEVEL() >= 2) && !(irand() & 3) && (self->playerDist < 4.84f)) {
                StoreMotionParamsBoth_2609A8(self, 0x32, 0x1B, 0x45, 1, 0x28);
                var_s6 = 0x4E2;
                res22 = EM_RES(self);
                motA = EM_RES_REC(res22, 0x19E8);
                slot20 = EM_RES_SLOT(res22, 0x19EC);
                self->timer2 = 35.0f;
                motB = slot20 + res22;
                if (AT_TOP_LEVEL()) {
                    res207 = EM_RES(self);
                    self->timer2 = 25.0f;
                    motB = EM_RES_REC(res207, 0x19F0);
                }
            }
            break;
        case 0x260:                             /* switch 2 */
            pick15 = irand() % 5U;
            switch (pick15) {                /* switch 22 */
            default:                            /* switch 22 */
            case 0:                             /* switch 22 */
                StoreMotionParams_2609E0(self, 0x46, 0x30, 0x37, 1, 0x28);
                Set_Fields_1884_1894_2609F8(self, 0x46, 0x30, 0x3E, 1, 0x28);
                res23 = EM_RES(self);
                motA = EM_RES_REC(res23, 0x3080);
                motB = EM_RES_REC(res23, 0x3084);
                if (GAME_LEVEL() >= 5) {
                    res208 = EM_RES(self);
                    motB = EM_RES_REC(res208, 0x3088);
                }
                self->timerA = 0x28;
                self->timer2 = 30.0f;
                break;
            case 1:                             /* switch 22 */
                StoreMotionParamsBoth_2609A8(self, 0x46, 0x31, 0x3E, 1, 0x28);
                res24 = EM_RES(self);
                slot21 = EM_RES_SLOT(res24, 0x30CC);
                motA = slot21 + res24;
                motB = EM_RES_REC(res24, 0x30D0);
                if (GAME_LEVEL() >= 5) {
                    res209 = EM_RES(self);
                    motB = EM_RES_REC(res209, 0x30D4);
                }
                self->timerA = 0xF;
                self->timer2 = 30.0f;
                break;
            case 2:                             /* switch 22 */
                StoreMotionParamsBoth_2609A8(self, 0x46, 0x30, 0x3E, 1, 0x28);
                res25 = EM_RES(self);
                slot22 = EM_RES_SLOT(res25, 0x308C);
                motA = slot22 + res25;
                motB = EM_RES_REC(res25, 0x3090);
                if (GAME_LEVEL() >= 5) {
                    res210 = EM_RES(self);
                    motB = EM_RES_REC(res210, 0x3094);
                }
                self->timerA = 0x1E;
                self->timer2 = 30.0f;
                break;
            case 3:                             /* switch 22 */
                StoreMotionParamsBoth_2609A8(self, 0x46, 0x31, 0x3E, 1, 0x28);
                res26 = EM_RES(self);
                slot5 = EM_RES_SLOT(res26, 0x30A4);
                motA = slot5 + res26;
                motB = EM_RES_REC(res26, 0x30A8);
                if (GAME_LEVEL() >= 5) {
                    res211 = EM_RES(self);
                    motB = EM_RES_REC(res211, 0x30AC);
                }
                self->timerA = 0x1E;
                self->timer2 = 30.0f;
                break;
            case 4:                             /* switch 22 */
                StoreMotionParams_2609E0(self, 0x46, 0x30, 0x37, 1, 0x28);
                Set_Fields_1884_1894_2609F8(self, 0x46, 0x31, 0x3E, 1, 0x28);
                res27 = EM_RES(self);
                motA = EM_RES_REC(res27, 0x30B0);
                motB = EM_RES_REC(res27, 0x30B4);
                if (GAME_LEVEL() >= 5) {
                    res212 = EM_RES(self);
                    motB = EM_RES_REC(res212, 0x30B8);
                }
                self->timerA = 0x32;
                self->timer2 = 30.0f;
                break;
            }
            if ((GAME_LEVEL() >= 2) && !(irand() & 3) && (self->playerDist < 4.84f)) {
                StoreMotionParamsBoth_2609A8(self, 0x46, 0x1B, 0x45, 1, 0x28);
                var_s6 = 0x4E2;
                res28 = EM_RES(self);
                motA = EM_RES_REC(res28, 0x30D8);
                slot6 = EM_RES_SLOT(res28, 0x30DC);
                self->timer2 = 35.0f;
                motB = slot6 + res28;
                if (AT_TOP_LEVEL()) {
                    res213 = EM_RES(self);
                    self->timer2 = 25.0f;
                    motB = EM_RES_REC(res213, 0x30E0);
                }
            }
            break;
        case 0x264:                             /* switch 2 */
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x50, 0x33, 0x3E, -1, 0);
                res29 = EM_RES(self);
                motA = EM_RES_REC(res29, 0x328C);
                motB = EM_RES_REC(res29, 0x3290);
                if (AT_TOP_LEVEL()) {
                    res214 = EM_RES(self);
                    motB = EM_RES_REC(res214, 0x3294);
                }
                self->timer2 = 30.0f;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x50, 0x36, 0x3E, -1, 0);
                res30 = EM_RES(self);
                motA = EM_RES_REC(res30, 0x32B8);
                motB = EM_RES_REC(res30, 0x32BC);
                if (AT_TOP_LEVEL()) {
                    res215 = EM_RES(self);
                    motB = EM_RES_REC(res215, 0x32C0);
                }
                self->timer2 = 30.0f;
            }
            break;
        case 0x265:                             /* switch 2 */
            if (self->emFlags2 & 0x20000000) {
                pick2 = irand() % 3U;
                switch (pick2) {           /* switch 23; irregular */
                default:                        /* switch 23 */
                case 0:                         /* switch 23 */
                    StoreMotionParamsBoth_2609A8(self, 0x50, 0x39, 0x3E, 0, 0xf0);
                    res33 = EM_RES(self);
                    motA = EM_RES_REC(res33, 0x38F0);
                    motB = EM_RES_REC(res33, 0x38F4);
                    if (AT_TOP_LEVEL()) {
                        res218 = EM_RES(self);
                        motB = EM_RES_REC(res218, 0x38F8);
                    }
                    break;
                case 1:                         /* switch 23 */
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0x39, 0x37, 0, 0xf0);
                    res32 = EM_RES(self);
                    motA = EM_RES_REC(res32, 0x38FC);
                    motB = EM_RES_REC(res32, 0x3900);
                    if (AT_TOP_LEVEL()) {
                        res217 = EM_RES(self);
                        motB = EM_RES_REC(res217, 0x3904);
                    }
                    break;
                case 2:                         /* switch 23 */
                    StoreMotionParamsBoth_2609A8(self, 0x50, 0x39, 0x37, 0, 0xf0);
                    res34 = EM_RES(self);
                    motA = EM_RES_REC(res34, 0x391C);
                    motB = EM_RES_REC(res34, 0x3920);
                    if (AT_TOP_LEVEL()) {
                        res219 = EM_RES(self);
                        motB = EM_RES_REC(res219, 0x3924);
                    }
                    break;
                }
            } else {
                pick3 = irand() % 3U;
                switch (pick3) {           /* switch 24; irregular */
                default:                        /* switch 24 */
                case 0:                         /* switch 24 */
                    StoreMotionParamsBoth_2609A8(self, 0x50, 0x38, 0x37, 0, 0xf0);
                    res2 = EM_RES(self);
                    motA = EM_RES_REC(res2, 0x37A0);
                    if (AT_TOP_LEVEL()) {
                        res221 = EM_RES(self);
                        child6 = self->unk744;
                        motB = EM_RES_REC(res221, 0x37A8);
                        if (child6 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child6, 8);
                        }
                    } else {
                        res221 = EM_RES(self);
                        child7 = self->unk744;
                        motB = EM_RES_REC(res221, 0x37A4);
                        if (child7 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child7, 7);
                        }
                    }
                    break;
                case 1:                         /* switch 24 */
                    StoreMotionParamsBoth_2609A8(self, 0x50, 0x39, 0x3E, 0, 0xf0);
                    res1 = EM_RES(self);
                    motA = EM_RES_REC(res1, 0x37D0);
                    if (AT_TOP_LEVEL()) {
                        res220 = EM_RES(self);
                        child4 = self->unk744;
                        motB = EM_RES_REC(res220, 0x37D4);
                        if (child4 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child4, 0xA);
                        }
                    } else {
                        res220 = EM_RES(self);
                        child5 = self->unk744;
                        motB = EM_RES_REC(res220, 0x37D4);
                        if (child5 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child5, 9);
                        }
                    }
                    break;
                case 2:                         /* switch 24 */
                    StoreMotionParams_2609E0(self, 0x50, 0x38, 0x37, 0, 0xf0);
                    Set_Fields_1884_1894_2609F8(self, 0x78, 0x39, 0x3E, 0, 0xf0);
                    res222 = EM_RES(self);
                    motA = EM_RES_REC(res222, 0x37DC);
                    if (AT_TOP_LEVEL()) {
                        res223 = EM_RES(self);
                        child8 = self->unk744;
                        motB = EM_RES_REC(res223, 0x37E4);
                        if (child8 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child8, 0xC);
                        }
                    } else {
                        res223 = EM_RES(self);
                        child9 = self->unk744;
                        motB = EM_RES_REC(res223, 0x37E0);
                        if (child9 != 0) {
                            ForwardAnimParamPairByIndex_27EA50(child9, 0xB);
                        }
                    }
                    break;
                }
            }
            self->timer2 = 30.0f;
            break;
        case 0x220:                             /* switch 2 */
            if (self->playerDist > 4.0f) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0xD, 0x3E, -1, 0);
                res35 = EM_RES(self);
                slot3 = EM_RES_SLOT(res35, 0x1C44);
                slot23 = EM_RES_SLOT(res35, 0x1C48);
                motA = slot3 + res35;
                motB = slot23 + res35;
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
            res36 = EM_RES(self);
            motA = EM_RES_REC(res36, 0x1C30);
            motB = EM_RES_REC(res36, 0x1C34);
            if (AT_TOP_LEVEL()) {
                var_s6 = 0x58;
                motB = EM_RES_REC(EM_RES(self), 0x1C38);
                var_s5 = 0x4D;
            } else {
                var_s6 = 0x58;
                var_s5 = 0x4C;
            }
            break;
        case 0x221:                             /* switch 2 */
            StoreMotionParamsBoth_2609A8(self, 0x32, 0, 0x3E, 0, 0xf0);
            if (self->emFlags & 0x10000000) {
                self->unk17C3 = 1U;
            } else {
                self->unk17C3 = 0U;
            }
            motSel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
            if (self->playerDist > 4.0f) {
                if (irand() & 1) {
                    StoreMotionParamsBoth_2609A8(self, 0x32, 0, 0x3E, 0, 0xf0);
                    res37 = EM_RES(self);
                    slot3 = EM_RES_SLOT(res37, 0x1C28);
                    slot23 = EM_RES_SLOT(res37, 0x1C2C);
                    motA = slot3 + res37;
                    motB = slot23 + res37;
                    break;
                }
                StoreMotionParamsBoth_2609A8(self, 0x32, 0, 0x3E, 0, 0xf0);
                res38 = EM_RES(self);
                motA = EM_RES_REC(res38, 0x1CC4);
                motB = EM_RES_REC(res38, 0x1CC8);
                if (AT_TOP_LEVEL()) {
                    res224 = EM_RES(self);
                    motB = EM_RES_REC(res224, 0x1CCC);
                }
            } else if (irand() & 1) {
                res225 = EM_RES(self);
                slot7 = EM_RES_SLOT(res225, 0x1CB8);
                motA = slot7 + res225;
                motB = EM_RES_REC(res225, 0x1CBC);
                if (AT_TOP_LEVEL()) {
                    res226 = EM_RES(self);
                    motB = EM_RES_REC(res226, 0x1CC0);
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x32, 0, 0x3E, 0, 0xf0);
                res39 = EM_RES(self);
                motA = EM_RES_REC(res39, 0x1C30);
                motB = EM_RES_REC(res39, 0x1C34);
                if (AT_TOP_LEVEL()) {
                    var_s6 = 0x58;
                    motB = EM_RES_REC(EM_RES(self), 0x1C38);
                    var_s5 = 0xAF;
                } else {
                    var_s6 = 0x58;
                    var_s5 = 0xAE;
                }
            }
            break;
        case 0x222:                             /* switch 2 */
            if (self->playerDist > 4.0f) {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0xD, 0x3E, -1, 0);
                res40 = EM_RES(self);
                slot3 = EM_RES_SLOT(res40, 0x1C44);
                slot23 = EM_RES_SLOT(res40, 0x1C4C);
                motA = slot3 + res40;
                motB = slot23 + res40;
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x1E, 0x22, 0x37, 0, 0xf0);
            res41 = EM_RES(self);
            motA = EM_RES_REC(res41, 0x1C70);
            motB = EM_RES_REC(res41, 0x1C74);
            if (AT_TOP_LEVEL()) {
                res228 = EM_RES(self);
                motB = EM_RES_REC(res228, 0x1C78);
            }
            break;
        case 0x223:                             /* switch 2 */
            self->timer2 = 30.0f;
            if ((irand() & 1) && (self->weapon36D != 0)) {
                pick4 = irand() % 3U;
                switch (pick4) {           /* switch 25; irregular */
                default:                        /* switch 25 */
                case 0:                         /* switch 25 */
                    res229 = EM_RES(self);
                    slot8 = EM_RES_SLOT(res229, 0x2DB8);
                    motA = slot8 + res229;
                    motB = EM_RES_REC(res229, 0x2DBC);
                    if (AT_TOP_LEVEL()) {
                        res230 = EM_RES(self);
                        motB = EM_RES_REC(res230, 0x2DC0);
                    }
                    StoreMotionParams_2609E0(self, 0x1E, 0x2B, 0x37, -1, 0);
                    Set_Fields_1884_1894_2609F8(self, 0x1E, 0x2B, 0x3E, -1, 0);
                    break;
                case 1:                         /* switch 25 */
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0x2E, 0x3E, -1, 0);
                    res43 = EM_RES(self);
                    motA = EM_RES_REC(res43, 0x2D94);
                    motB = EM_RES_REC(res43, 0x2D98);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x2D9C);
                        }
                    }
                    break;
                case 2:                         /* switch 25 */
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0x2E, 0x3E, -1, 0);
                    res44 = EM_RES(self);
                    motA = EM_RES_REC(res44, 0x2DA0);
                    motB = EM_RES_REC(res44, 0x2DA4);
                    if (AT_TOP_LEVEL()) {
                        {
                            s32 base = EM_RES(self);
                            motB = EM_RES_REC(base, 0x2DA8);
                        }
                    }
                    break;
                }
                self->timerA = 0x32;
                break;
            }
            if (irand() & 1) {
                StoreMotionParams_2609E0(self, 0x1E, 0x2F, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x1E, 0x2F, 0x3E, -1, 0);
                res45 = EM_RES(self);
                motA = EM_RES_REC(res45, 0x2D7C);
                motB = EM_RES_REC(res45, 0x2D80);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2D84);
                    }
                }
                self->timerA = 0x32;
                break;
            }
            StoreMotionParamsBoth_2609A8(self, 0x28, 0x2F, 0x3E, -1, 0);
            res46 = EM_RES(self);
            motA = EM_RES_REC(res46, 0x2E00);
            motB = EM_RES_REC(res46, 0x2E04);
            if (AT_TOP_LEVEL()) {
                {
                    s32 base = EM_RES(self);
                    motB = EM_RES_REC(base, 0x2E08);
                }
            }
            self->timerA = 0x1E;
            break;
        case 0x275:                             /* switch 2 */
        case 0x276:                             /* switch 2 */
            if (self->playerDist < 9.0f) {
                var_s0_3 = irand() % 3U;
                if (self->emFlags2 & 0x80) {
                    var_s0_3 = 1;
                    if (irand() & 1) {
                        var_s0_3 = 3;
                    }
                }
                temp_a2_2 = self->emFlags2;
                if (temp_a2_2 & 0x100) {
                    var_s0_3 = 1;
                }
                if (temp_a2_2 & 0x10000) {
                    var_s0_3 = 1;
                }
                if (temp_a2_2 & 0x200) {
                    var_s0_3 = (temp_a2_2 & 0x80) ? 3U : 1U;
                }
                if ((self->unk760 > 0.7853982f) && !(temp_a2_2 & 0x10380)) {
                    res47 = EM_RES(self);
                    motA = EM_RES_REC(res47, 0x2310);
                    motB = EM_RES_REC(res47, 0x2314);
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 0x2A, 0x39, 0, 0xf5);
                } else {
                    switch (var_s0_3) {         /* switch 26 */
                    default:                    /* switch 26 */
                    case 0:                     /* switch 26 */
                        res240 = EM_RES(self);
                        motA = EM_RES_REC(res240, 0x22BC);
                        motB = EM_RES_REC(res240, 0x22C0);
                        if (AT_TOP_LEVEL()) {
                            res241 = EM_RES(self);
                            motB = EM_RES_REC(res241, 0x22C4);
                        }
                        StoreMotionParamsBoth_2609A8(self, 0x1E, 0x27, 0x38, 0, 0xf5);
                        break;
                    case 1:                     /* switch 26 */
                        res235 = EM_RES(self);
                        motA = EM_RES_REC(res235, 0x22C8);
                        motB = EM_RES_REC(res235, 0x22CC);
                        if (AT_TOP_LEVEL()) {
                            res236 = EM_RES(self);
                            motB = EM_RES_REC(res236, 0x22D0);
                        }
                        StoreMotionParamsBoth_2609A8(self, 0x1E, 0x26, 0x38, 0, 0xf5);
                        break;
                    case 2:                     /* switch 26 */
                        res242 = EM_RES(self);
                        motA = EM_RES_REC(res242, 0x22D4);
                        motB = EM_RES_REC(res242, 0x22D8);
                        if (AT_TOP_LEVEL()) {
                            res243 = EM_RES(self);
                            motB = EM_RES_REC(res243, 0x22DC);
                        }
                        StoreMotionParamsBoth_2609A8(self, 0x32, 0x28, 0x38, 0, 0xf5);
                        break;
                    case 3:                     /* switch 26 */
                        res237 = EM_RES(self);
                        motA = EM_RES_REC(res237, 0x2318);
                        motB = EM_RES_REC(res237, 0x231C);
                        if (AT_TOP_LEVEL()) {
                            res239 = EM_RES(self);
                            motB = EM_RES_REC(res239, 0x2320);
                        }
                        StoreMotionParamsBoth_2609A8(self, 0x32, 0, 0x3E, -1, 0);
                        break;
                    }
                }
            } else if (self->emFlags2 & 0x80) {
                res231 = EM_RES(self);
                motA = EM_RES_REC(res231, 0x22EC);
                motB = EM_RES_REC(res231, 0x22F0);
                if (AT_TOP_LEVEL()) {
                    res232 = EM_RES(self);
                    motB = EM_RES_REC(res232, 0x22F4);
                }
                StoreMotionParamsBoth_2609A8(self, 0x32, 0xA, 0x3E, -1, 0);
            } else {
                res233 = EM_RES(self);
                motA = EM_RES_REC(res233, 0x2324);
                motB = EM_RES_REC(res233, 0x2328);
                if (AT_TOP_LEVEL()) {
                    res234 = EM_RES(self);
                    motB = EM_RES_REC(res234, 0x232C);
                }
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0xA, 0x3E, -1, 0);
            }
            self->timer2 = 35.0f;
            break;
        case 0x256:                             /* switch 2 */
            pick5 = irand() % 6U;
            switch (pick5) {               /* switch 27 */
            default:                            /* switch 27 */
            case 0:                             /* switch 27 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res3 = EM_RES(self);
                motA = EM_RES_REC(res3, 0x2A8C);
                motB = EM_RES_REC(res3, 0x2A90);
                if (self->emFlags2 & 0x04000000) {
                    motB = EM_RES_REC(res3, 0x2A94);
                }
                break;
            case 1:                             /* switch 27 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res4 = EM_RES(self);
                motA = EM_RES_REC(res4, 0x2A98);
                motB = EM_RES_REC(res4, 0x2A9C);
                if (self->emFlags2 & 0x04000000) {
                    motB = EM_RES_REC(res4, 0x2AA0);
                }
                break;
            case 3:                             /* switch 27 */
                StoreMotionParams_2609E0(self, 0x28, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x28, 0, 0x3E, -1, 0);
                res5 = EM_RES(self);
                motA = EM_RES_REC(res5, 0x2AB0);
                motB = EM_RES_REC(res5, 0x2AB4);
                if (self->emFlags2 & 0x04000000) {
                    motB = EM_RES_REC(res5, 0x2AB8);
                }
                break;
            case 4:                             /* switch 27 */
                if (GAME_LEVEL() >= 3) {
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0x11, 0x4E, -1, 0);
                    res6 = EM_RES(self);
                    motA = EM_RES_REC(res6, 0x2ABC);
                    motB = EM_RES_REC(res6, 0x2AC0);
                    if (self->emFlags2 & 0x04000000) {
                        motB = EM_RES_REC(res6, 0x2AC4);
                    }
                    break;
                }
            case 2:                             /* switch 27 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res7 = EM_RES(self);
                motA = EM_RES_REC(res7, 0x2AA4);
                motB = EM_RES_REC(res7, 0x2AA8);
                if (self->emFlags2 & 0x04000000) {
                    motB = EM_RES_REC(res7, 0x2AAC);
                }
                break;
            case 5:                             /* switch 27 */
                if (self->emNo == 0x256) {
                    StoreMotionParams_2609E0(self, 0x28, 0, 0x37, -1, 0);
                    Set_Fields_1884_1894_2609F8(self, 0x28, 0, 0x3E, -1, 0);
                    res8 = EM_RES(self);
                    motA = EM_RES_REC(res8, 0x2AE4);
                    motB = EM_RES_REC(res8, 0x2AE8);
                    if (self->emFlags2 & 0x04000000) {
                        motB = EM_RES_REC(res8, 0x2AEC);
                    }
                } else {
                    StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                    Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x37, -1, 0);
                    res9 = EM_RES(self);
                    motA = EM_RES_REC(res9, 0x2B70);
                    motB = EM_RES_REC(res9, 0x2B74);
                    if (self->emFlags2 & 0x04000000) {
                        motB = EM_RES_REC(res9, 0x2B78);
                    }
                }
                break;
            }
            break;
        case 0x27E:                             /* switch 2 */
            pick6 = irand() % 6U;
            switch (pick6) {               /* switch 28 */
            default:                            /* switch 28 */
            case 0:                             /* switch 28 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res48 = EM_RES(self);
                slot3 = EM_RES_SLOT(res48, 0x2A8C);
                slot23 = EM_RES_SLOT(res48, 0x2A94);
                motA = slot3 + res48;
                motB = slot23 + res48;
                break;
            case 1:                             /* switch 28 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res49 = EM_RES(self);
                slot3 = EM_RES_SLOT(res49, 0x2A98);
                slot23 = EM_RES_SLOT(res49, 0x2AA0);
                motA = slot3 + res49;
                motB = slot23 + res49;
                break;
            case 2:                             /* switch 28 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                res50 = EM_RES(self);
                slot3 = EM_RES_SLOT(res50, 0x2AA4);
                slot23 = EM_RES_SLOT(res50, 0x2AAC);
                motA = slot3 + res50;
                motB = slot23 + res50;
                break;
            case 3:                             /* switch 28 */
                StoreMotionParams_2609E0(self, 0x28, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x28, 0, 0x3E, -1, 0);
                res51 = EM_RES(self);
                slot3 = EM_RES_SLOT(res51, 0x2AB0);
                slot23 = EM_RES_SLOT(res51, 0x2AB8);
                motA = slot3 + res51;
                motB = slot23 + res51;
                break;
            case 4:                             /* switch 28 */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x11, 0x4E, -1, 0);
                res52 = EM_RES(self);
                slot3 = EM_RES_SLOT(res52, 0x2ABC);
                slot23 = EM_RES_SLOT(res52, 0x2AC4);
                motA = slot3 + res52;
                motB = slot23 + res52;
                break;
            case 5:                             /* switch 28 */
                StoreMotionParams_2609E0(self, 0x14, 0, 0x37, -1, 0);
                Set_Fields_1884_1894_2609F8(self, 0x14, 0, 0x37, -1, 0);
                res9 = EM_RES(self);
                motA = EM_RES_REC(res9, 0x2B70);
                motB = EM_RES_REC(res9, 0x2B74);
                if (self->emFlags2 & 0x04000000) {
                    motB = EM_RES_REC(res9, 0x2B78);
                }
                break;
            }
            break;
        case 0x25B:                             /* switch 2 */
            pick7 = irand() % 7U;
            switch (pick7) {               /* switch 29 */
            default:                            /* switch 29 */
            case 0:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res54 = EM_RES(self);
                motA = EM_RES_REC(res54, 0x2CAC);
                motB = EM_RES_REC(res54, 0x2CB0);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CB4);
                    }
                }
                break;
            case 1:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res55 = EM_RES(self);
                motA = EM_RES_REC(res55, 0x2CB8);
                motB = EM_RES_REC(res55, 0x2CBC);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CC0);
                    }
                }
                break;
            case 2:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res56 = EM_RES(self);
                motA = EM_RES_REC(res56, 0x2CE8);
                motB = EM_RES_REC(res56, 0x2CEC);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CF0);
                    }
                }
                break;
            case 3:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res57 = EM_RES(self);
                motA = EM_RES_REC(res57, 0x2CDC);
                motB = EM_RES_REC(res57, 0x2CE0);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CF0);
                    }
                }
                self->unk1770 = 15.0f;
                break;
            case 4:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res58 = EM_RES(self);
                motA = EM_RES_REC(res58, 0x2D24);
                motB = EM_RES_REC(res58, 0x2D28);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2D2C);
                    }
                }
                self->unk1770 = 15.0f;
                break;
            case 5:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res59 = EM_RES(self);
                motA = EM_RES_REC(res59, 0x2CC4);
                motB = EM_RES_REC(res59, 0x2CC8);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CCC);
                    }
                }
                break;
            case 6:                             /* switch 29 */
            case 7:                             /* switch 29 */
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x37, -1, 0);
                res60 = EM_RES(self);
                motA = EM_RES_REC(res60, 0x2CD0);
                motB = EM_RES_REC(res60, 0x2CD4);
                if (AT_TOP_LEVEL()) {
                    {
                        s32 base = EM_RES(self);
                        motB = EM_RES_REC(base, 0x2CD8);
                    }
                }
                break;
            }
            if (self->unk17C3 != 0) {
                motSel &= ~2;
            } else {
                motSel |= 2;
            }
            break;
        }
        turnScale = 1.0f;
        level = GAME_LEVEL();
        switch (level) {                      /* switch 30 */
        case 5:                                     /* switch 30 */
            break;
        default:                                    /* switch 30 */
        case 1:                                     /* switch 30 */
            turnScale = 0.75f;
            break;
        case 2:                                     /* switch 30 */
            turnScale = 0.8f;
            break;
        case 3:                                     /* switch 30 */
        case 4:                                     /* switch 30 */
            turnScale = 0.9f;
            break;
        }
        emNo4 = self->emNo;
        if (emNo4 < 0x245) {
            if (emNo4 >= 0x242) {
                turnScale = 1.0f;
            }
        }
        self->timerA = (f32) self->timerA * turnScale;
        func_002A8578(self, motA, motB, 0xA, 0.0f, motSel, 0);
        res161 = EM_RES(self);
        if (motA == (EM_RES_REC(res161, 0x2218))) {
            if (AT_TOP_LEVEL()) {
                switch (self->emNo) {
                case 0x270:
                    InitRenderStruct_2A8608(self, 0xC8, 0x10, 0, 2, 0);
                    break;
                case 0x271:
                    InitRenderStruct_2A8608(self, 0xC8, 0x12, 0, 2, 0);
                    break;
                case 0x272:
                    InitRenderStruct_2A8608(self, 0xC8, 0x16, 0, 2, 0);
                    break;
                case 0x273:
                    InitRenderStruct_2A8608(self, 0xC8, 0x14, 0, 2, 0);
                    break;
                case 0x274:
                    InitRenderStruct_2A8608(self, 0xC8, 0xE, 0, 2, 0);
                    break;
                }
            } else {
                switch (self->emNo) {
                case 0x270:
                    InitRenderStruct_2A8608(self, 0xC8, 0xF, 0, 2, 0);
                    break;
                case 0x271:
                    InitRenderStruct_2A8608(self, 0xC8, 0x11, 0, 2, 0);
                    break;
                case 0x272:
                    InitRenderStruct_2A8608(self, 0xC8, 0x15, 0, 2, 0);
                    break;
                case 0x273:
                    InitRenderStruct_2A8608(self, 0xC8, 0x13, 0, 2, 0);
                    break;
                case 0x274:
                    InitRenderStruct_2A8608(self, 0xC8, 0xD, 0, 2, 0);
                    break;
                }
            }
        }
        if ((var_s6 ^ 0x4E2) != 0) {
            InitRenderStruct_2A8608(self, var_s6, var_s5, 0, var_t0, var_t1);
        }
        self->timer = self->rot.y;
        self->step += 1;
        /* fallthrough */
    case 1:                                         /* switch 1 */
        temp_f1 = self->timer2;
        if (temp_f1 > 0.0f) {
            self->emFlags |= 0x800000;
            self->timer2 = temp_f1 - self->speedRate;
        }
        temp_v0_168 = self->timerA;
        if (temp_v0_168 != 0) {
            from = &self->pos->x;
            self->timerA = temp_v0_168 - 1;
            temp_f0 = Turn_dest(from, self->timer, &((cGameObj *)Getplayer())->pos->x, self->speedRate * 0.19634955f);
            temp_f1_2 = self->timer + temp_f0;
            self->timer = temp_f1_2;
            self->timer = Adjust_theta(temp_f1_2);
            temp_f1_3 = self->rot.y + temp_f0;
            self->rot.y = temp_f1_3;
            self->rot.y = Adjust_theta(temp_f1_3);
        }
        if (moveMotion(self) != 0) {
            cObjBase_addNullSpeed_Rotation(self, 1.0f);
            cObjBase_addNullSpeed(self, 1.0f);
            if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(player) == 0) {
                func_002705D8(self);
            } else {
                goto block_799;
            }
        } else {
            self->nullSpeed.z = self->nullSpeed.z * self->timer3;
            cObjBase_addNullSpeed_Rotation(self, 1.0f);
            cObjBase_addNullSpeed(self, 1.0f);
        default:                                    /* switch 1 */
            if (self->timerB == 0) {
                if (self->emNo == 0x222) {
                    temp_v1_103 = self->seqFlags;
                    if (temp_v1_103 & 2) {
                        self->seqFlags = temp_v1_103 & 0xFFFD;
                        self->unk1865 = 2;
                        self->unk17D4 = 6.0f;
                    }
                }
                if (self->timerB != 0) {
                    goto block_761;
                }
            } else {
block_761:
                emNo2 = self->emNo;
                switch (emNo2) {              /* switch 33 */
                case 0x250:                         /* switch 33 */
                case 0x251:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                    }
                    break;
                case 0x260:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                    }
                    break;
                case 0x20B:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0xA, 0, 0x37, 0, 0x111);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0x111);
                    }
                    break;
                case 0x20C:                         /* switch 33 */
                case 0x24F:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0xA, 0, 0x3D, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0xf0);
                    }
                    break;
                case 0x220:                         /* switch 33 */
                case 0x221:                         /* switch 33 */
                case 0x222:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 5, 0, 0x3D, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3F, -1, 0);
                    }
                    break;
                case 0x278:                         /* switch 33 */
                case 0x279:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                    }
                    break;
                case 0x256:                         /* switch 33 */
                case 0x27E:                         /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, -1, 0);
                    }
                    break;
                default:                            /* switch 33 */
                    StoreMotionParamsBoth_2609A8(self, 0xF, 0, 0x3D, -1, 0);
                    if (self->seqFlags & 2) {
                        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
                    }
                    break;
                }
            }
            if (self->emNo == 0x208) {
                fx1 = self->fx4;
                if ((fx1 != 0) && (Obj1D00_IsSet_Byte_2F4_EqFour_Byte_2F5_1D0B08(fx1) == 0)) {
                    self->emFlags |= 0x80000000;
                }
            }
            if (self->emNo == 0x224) {
                temp_a1_150 = (s32)self->weapon375;
                if (temp_a1_150 != 0) {
                    if (self->seqFlags & 2) {
                        SetOrientByType_26AF20(self, temp_a1_150, 9);
                    } else {
                        SetOrientByType_26AF20(self, temp_a1_150, 8);
                    }
                    if ((self->seqFlags & 0x10) && (irand() & 1) && (GAME_LEVEL() >= 2)) {
                        self->step = 0U;
                        self->stepArg = 1U;
                    }
                }
                self->seqFlags &= 0xFFED;
            }
            func_00260B30(self);
            if ((GAME_LEVEL() >= 3) && (self->seqFlags & 0x10)) {
                if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(player) != 0) {
block_799:
                    self->stepArg = 0U;
                    self->mode = 0;
                    self->step = 0U;
                    self->phase = 0x6C;
                    break;
                }
                if (self->emNo == 0x25B) {
                    self->unk1864 = 0U;
                }
                if ((self->unk1864 != 0) || (func_00262AA8(self) == 0)) {
                    goto block_804;
                }
            } else {
block_804:
                if (self->timerC != 0) {
                    self->emFlags2 &= 0xFFFFFBFF;
                }
                emNo5 = self->emNo;
                if (emNo5 != 0x260) {
                    if (emNo5 >= 0x260) {
                        if (emNo5 < 0x266) {
                            if (emNo5 >= 0x264) {
                                goto block_810;
                            }
                        }
                    }
                } else {
block_810:
                    self->seqFlags &= 0xFEFF;
                }
            }
        }
        break;
    }
}
