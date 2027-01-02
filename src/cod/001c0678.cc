/* sn-2.95.3-136 matched TU. C++, as plain C gives the block locals of sibling cases stack slots of
 * their own: 26 words differ (of 1684). */
extern "C" {

#include "godhand/cOmEntry.h"
#include "godhand/cVec.h"
#include "godhand/DispMgr.h"
#include "godhand/bitWord.h"
#include "godhand/cActionButton.h"
#include "godhand/cCamera.h"
#include "godhand/cCockScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageGive.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cHeatSys.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cMessage.h"
#include "godhand/cObj.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cScenario.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/gameWork.h"
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/rand.h"

/* setPos (vtable entry 14) as cVtEnt has it: its pointer is a void *. */
typedef void (*SetPosFn)(void *self, cVec *pos);

/* The helpers here are our guess; each comment gives what shows it. */

/* o's setPos (0x1C072C to 0x1C073C). */
static __inline__ void objSetPos(cGameObj *o, cVec *p)
{
    cGameObjVt *vt = cGameObj_vt(o);

    /* (char *): a delta is in bytes */
    vt->setPos((char *)o + vt->setPosDelta, p);
}

/* When the player's hp is full the item also pays gold. Every read of the player goes through
 * Getplayer() again (0x1C0E50, 0x1C0E58). */
static __inline__ void item_fullGold(cOmEntry *self, int gold)
{
    int hp = Getplayer()->hp;
    int max = Getplayer()->hpMax;

    if (hp == max) {
        /* (cGameObj *): the item is a cGameObj through cOmBase. */
        func_001C2408((cGameObj *)self, gold);
    }
}

/* Add add to the player's hp, at most hpMax. The sum comes after both reads (0x1C0E88 to
 * 0x1C0E90). */
static __inline__ void item_addHp(int add)
{
    int hp = Getplayer()->hp;
    int max = Getplayer()->hpMax;
    int n = hp + add;

    if (n > max) {
        n = Getplayer()->hpMax;
    }
    cGameObj_setHpClamped(Getplayer(), n);
}

/* The pick-up sound on the player: 2, 0xC8 when bit 0x1000 of his 0x15F4 word is set, else
 * 0, se. */
static __inline__ void item_getSe(cGameObj *player, int se)
{
    /* (pl00 *): the player is a pl00; (struct cObj *): the player is the sound's object as its
     * cObj. */
    if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530((pl00 *)player)) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xC8, (struct cObj *)player, 0, 0, 0, 0);
    } else {
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, se, (struct cObj *)player, 0, 0, 0, 0);
    }
}

/* Bit bit of state. 64-bit and signed, as retail's dsra has it (0x1C0770, 0x1C0A78). */
static __inline__ long item_stateBit(long state, int bit)
{
    return (state >> bit) & 1;
}

/* Set bit no of the flag words that start at GameWork.flags; 32 to 63 are in the second word,
 * unk588, which retail reaches from flags' address (0x1C1824, 0x1C182C). */
static __inline__ void item_setGameFlag(int no)
{
    /* (unsigned int *): flags is an int */
    SetBitArray((unsigned int *)&D_00747A24, no);
}

/* Lower the tint alpha by 0.02 a frame from at most 1.0, see-through meanwhile; at 0.15 or under,
 * set it to 0, always drawn instead of see-through, and end the item (mode 1). */
static __inline__ void item_fadeOut(cOmEntry *self)
{
    if (self->base.tint.w > 1.0f) {
        self->base.tint.w = 1.0f;
    }
    self->base.tint.w -= 0.02f;
    self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
    if (self->base.tint.w <= 0.15f) {
        self->base.objFlags |= CMODEL_F_SHOWN;
        self->base.tint.w = 0.0f;
        self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        /* (cGameObj *): the item is a cGameObj through cOmBase. */
        cGameObj_setPhase((cGameObj *)self, 1, 0, 0);
    }
}

/* The item's state machine (step, 0x2F6). First, for the items of IsSpecialAnim_1C24A0, snap x
 * and z onto the scene's hit node. Steps:
 * 0 starts the drop, but an item fixed in place goes to 2;
 * 1 drops it, stopping it on floor and ceiling, and under -900 starts it again at the player
 *   (the snapping items) or ends it (mode 1);
 * 2 waits until its block object is broken;
 * 3 keeps it on the floor and spins it, unless it is fixed in place. While the player lives and no
 *   other item is being taken, it reacts to him in range: an entry with a prompt of its own offers
 *   it, and once it is pressed turns to him, leaves its parent, drops out of the save's item table
 *   or joins the room's used objects, and goes to 10 when it holds a drop; without one it has
 *   ENTRY_NO_PROMPT from then on. An entry with that is taken at once (func_001C24E8, step 4) for
 *   thirteen actor ids, and offers button prompt 6 for the others. A sparkle every 60 frames;
 * 4 gives what the item holds, by actor id, with its sound, and goes on to
 * 5, which raises, spins and fades it out;
 * 6 sets a new sparkle count and goes to 7;
 * 10 opens the lid (child 1);
 * 11 creates the box's drop, by dropItem: below 0x900 that item, for a god reel (0x900) or a skill
 *   (0xA00) gold when it is owned and else on to 20, 3000 gold for 0x9C2 and nothing for the rest
 *   below 0xA00. From 0xB00 up it stays in this step. The new item gets the box's pick-up bits;
 * 12 fades the box out, ending the item;
 * 20 makes the reel or skill object over it, 21 raises that and after 30 frames gives the reel or
 *   skill with its message, 22 fades the box out, 23 waits 120 frames, releases the object, ends
 *   the box and closes message 0x30F0.
 * Any other step only follows the parent, as all steps do at the end; the two returns (fallen out
 * in 1, the player dead in 3) skip that. */
__attribute__((section(".text.func_001C0678")))
void func_001C0678(cOmEntry *self)
{
    cGameObj *player = Getplayer();
    /* One int and one float for the three items that heal a part (0x1C0F44 to 0x1C0F64, 0x1C1030,
     * 0x1C1120). With locals of their own in each case, 18 words differ (of 1684). */
    int add;
    float amount;
    cVec from __attribute__((aligned(16)));
    cVec to __attribute__((aligned(16)));
    /* (cGameObj *): the item is a cGameObj through cOmBase. */
    cGameObj *obj = (cGameObj *)self;

    CVEC_ZERO(from);
    CVEC_ZERO(to);
    if (IsSpecialAnim_1C24A0(self) == 1) {
        cVec hit __attribute__((aligned(16)));

        CVEC_ZERO(hit);
        if (FindNodeByHit_2C2490(&D_005FEA60, cGameObj_vLockOn(obj), &hit) == 1) {
            cVec p __attribute__((aligned(16)));

            CVEC_COPY(p, cGameObj_vLockOn(obj));
            p.x = hit.x;
            p.z = hit.z;
            objSetPos(obj, &p);
        }
    }

    switch (self->base.step) {
    default:
        break;
    case 0:
        if (item_stateBit(self->state, OMENTRY_FIX_POS_BIT) == 1) {
            self->base.step = 2;
            break;
        }
        self->base.unk56A = irand() % 30 + 30;
        self->startY = self->base.pos->y;
        self->base.step++;
        /* fall through */
    case 1:
        cVec_copy3(&from, self->base.pos);
        CVEC_ADD_TO(*self->base.pos, &self->fall);
        cVec_copy3(&to, self->base.pos);
        self->fall.y -= self->gravity;
        if (self->fall.y < 0.0f && self->base.pos->y <= self->startY) {
            cVec hit __attribute__((aligned(16)));

            CVEC_ZERO(hit);
            from.y += 0.5f;
            to.y -= 1.0f;
            if (ChkLine(&from, &to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                if (self->base.pos->y < hit.y + 0.5f) {
                    self->base.pos->y = hit.y + 0.5f;
                    self->base.step = 2;
                }
            }
        } else {
            cVec hit __attribute__((aligned(16)));

            CVEC_ZERO(hit);
            from.y -= 0.5f;
            to.y += 1.0f;
            if (ChkLine(&from, &to, &hit, 0, 7, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                if (hit.y - 0.5f < self->base.pos->y) {
                    self->base.pos->y = hit.y - 0.5f;
                }
            }
        }
        if (cGameObj_vLockOn(obj)->y < -900.0f) {
            if (IsSpecialAnim_1C24A0(self) == 1) {
                self->fall.y = self->gravity * 10.0f;
                {
                    /* The method is looked up before the player's position is asked for, and
                     * &vtable[14] kept over the calls (0x1C09E0, 0x1C0A08): with objSetPos,
                     * 1682 instructions for 1684. */
                    cVtEnt *set = &obj->vtable[14];

                    /* (SetPosFn): the entry's pointer is a void *; (char *): delta is in
                     * bytes. */
                    ((SetPosFn)set->pfn)((char *)obj + set->delta, cGameObj_vLockOn(Getplayer()));
                }
                self->base.step = 0;
            } else {
                cGameObj_setPhase(obj, 1, 0, 0);
                return;
            }
        }
        break;
    case 2:
        if (self->blockObj == 0 || cScenario_isOmBreak_2C51E8(D_003C2F84, self->blockObj) == 1) {
            self->base.step++;
        }
        self->fall.x = 0.0f;
        self->fall.z = 0.0f;
        self->fall.y = -self->gravity;
        break;
    case 3:
        if (!item_stateBit(self->state, OMENTRY_FIX_POS_BIT)) {
            if (self->parent == 0) {
                cVec_copy3(&from, self->base.pos);
                CVEC_ADD_TO(*self->base.pos, &self->fall);
                cVec_copy3(&to, self->base.pos);
                self->fall.y -= self->gravity;
                if (self->fall.y <= 0.0f) {
                    cVec hit __attribute__((aligned(16)));

                    CVEC_ZERO(hit);
                    from.y += 0.5f;
                    to.y -= 1.0f;
                    if (ChkLine(&from, &to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                        if (self->base.pos->y < hit.y + 0.5f) {
                            self->base.pos->y = hit.y + 0.5f;
                            self->fall.y = -self->gravity;
                        }
                    }
                }
            }
            self->base.rot.y += 0.08726646f;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        }
        if (player->hp <= 0) {
            return;
        }
        if (D_007474A0.unk610 == 0xFFFF) {
            if (self->prompt == ENTRY_NO_PROMPT) {
                if (func_001C20D8(self) == 1) {
                    switch (self->base.actorId) {
                    default:
                        /* (struct PromptOwner *): the item is the prompt's owner. */
                        PromptOwner_offerActionPrompt((struct PromptOwner *)self);
                        break;
                    case 0x3BC: case 0x3C2: case 0x3C3: case 0x3C4: case 0x3CB:
                    case 0x3D2: case 0x3D6: case 0x3D7: case 0x3D8: case 0x3D9:
                    case 0x3E3: case 0x3EC: case 0x3ED:
                        func_001C24E8(obj);
                        break;
                    }
                }
            } else if (func_001C20D8(self) == 1) {
                if (self->pressed == 0) {
                    if (cGameObj_isFacedByPlayer(obj)) {
                        cActionButton_set(&D_00568288, 8, self->prompt, 0,
                                          /* (void (*)()): the button's type leaves the handler's
                                           * argument out; (int): it keeps that as a word */
                                          (void (*)())SetField_674_1C20C8, (int)self, 0);
                    } else {
                        cActionButton_set(&D_00568288, 7, self->prompt, 0,
                                          /* (void (*)()): the button's type leaves the handler's
                                           * argument out; (int): it keeps that as a word */
                                          (void (*)())SetField_674_1C20C8, (int)self, 0);
                    }
                } else {
                    self->base.rot.y += Turn_dest(&cGameObj_vLockOn(obj)->x,
                                                  cGameObj_vGetRot(obj)->y,
                                                  &cGameObj_vLockOn(Getplayer())->x, 3.14159274f);
                    self->base.rot.y = Adjust_theta(self->base.rot.y);
                    if (self->base.dropItem != 0xFFFF) {
                        self->base.step = 10;
                    } else {
                        self->prompt = ENTRY_NO_PROMPT;
                    }
                    /* (struct cObj *): the item is the sound's object; it starts with cObj. */
                    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFB, (struct cObj *)self, 0, 0, 0, 0);
                    self->parent = 0;
                    if (!TestBit(&self->base.flags0, 5)) {
                        cCoreSave_freeItem(&D_00569B70, self->entryId);
                    } else {
                        func_002BECB0(&D_005E8658, self->base.name);
                    }
                }
            }
        }
        if (--self->base.unk56A <= 0) {
            self->base.unk56A = 60;
            SetEffectPos(0, 0x1B, 0, self->base.pos, 1.0f, -1);
        }
        break;
    case 4:
        self->base.unk568 = 30;
        /* in this order: the other way round, 2 words differ (of 1684) */
        self->unk675 = 1;
        self->unk660 = 1;
        switch (self->base.actorId) {
        default:        /* ITEM_HP_FULL, and any other id */
            item_fullGold(self, 1000);
            item_addHp(Getplayer()->hpMax);
            ((pl00 *)Getplayer())->unk5F4 = 0;  /* (pl00 *): the player is a pl00 */
            item_getSe(player, 0xDC);
            break;
        case ITEM_HP_50:
            item_fullGold(self, 500);
            add = Getplayer()->hpMax;
            amount = add;
            amount *= 0.5f;
            add = amount;
            item_addHp(add);
            ((pl00 *)Getplayer())->unk5F4 = 0;  /* (pl00 *): the player is a pl00 */
            item_getSe(player, 0xDF);
            break;
        case ITEM_HP_30:
            item_fullGold(self, 200);
            add = Getplayer()->hpMax;
            amount = add;
            amount *= 0.3f;
            add = amount;
            item_addHp(add);
            ((pl00 *)Getplayer())->unk5F4 = 0;  /* (pl00 *): the player is a pl00 */
            item_getSe(player, 0xD2);
            break;
        case ITEM_HP_20:
            item_fullGold(self, 100);
            add = Getplayer()->hpMax;
            amount = add;
            amount *= 0.2f;
            add = amount;
            item_addHp(add);
            ((pl00 *)Getplayer())->unk5F4 = 0;  /* (pl00 *): the player is a pl00 */
            item_getSe(player, 0xD3);
            break;
        case ITEM_GOD_1:
            if (cCoreSave_getGodItemNum(&D_00569B70) >= cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 300);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xD4);
            break;
        case ITEM_GOD_2:
            if (cCoreSave_getGodItemNum(&D_00569B70) >= cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 700);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xDF);
            break;
        case ITEM_GOD_3:
            if (cCoreSave_getGodItemNum(&D_00569B70) >= cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 1500);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xDF);
            break;
        case ITEM_HEAT:
            if (D_005CB000.cur == D_005CB000.max) {
                func_001C2408(obj, 1000);
            }
            cHeatSys_AddHeatGage(&D_005CB000, 1, 120.0f);
            item_getSe(player, 0xDE);
            break;
        case 0x3E3:
            cCoreSave_addKeyCardNum(&D_00569B70, 1);
            item_getSe(player, 0xD3);
            break;
        case 0x3D9:
            cCoreSave_addKeyNum(&D_00569B70, 1);
            item_getSe(player, 0xD3);
            break;
        case 0x3D2:
            func_001C2408(obj, 3000);
            item_getSe(player, 0xDC);
            break;
        case 0x3D3:
            func_001C2408(obj, 200);
            item_getSe(player, 0xDC);
            break;
        case 0x3D4:     /* as 0x3D3, with its own copy in retail (0x1C1500) */
            func_001C2408(obj, 200);
            item_getSe(player, 0xDC);
            break;
        case 0x3D5:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDC);
            break;
        case ITEM_GOLD_200_B:
            func_001C2408(obj, 200);
            item_getSe(player, 0xD4);
            break;
        case ITEM_GOLD_1000:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDE);
            break;
        case ITEM_GOLD_2000:
            func_001C2408(obj, 2000);
            item_getSe(player, 0xDC);
            break;
        case ITEM_GOD_REEL: case ITEM_SKILL: case ITEM_GOLD_BOX: case 0x3DD:
            cCoreSave_addUpgradeLv(&D_00569B70, 0, 1);
            item_getSe(player, 0xDC);
            break;
        case ITEM_PL_TIMER:
            /* (char *): func_0012C708 takes the player as bytes. */
            func_0012C708((char *)player);
            item_getSe(player, 0xDF);
            /* (struct cObj *): the item is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFC, (struct cObj *)self, 0, 0, 0, 0);
            break;
        case 0x3BC:
            item_getSe(player, 0xD3);
            break;
        case 0x3C2:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDC);
            break;
        case ITEM_GOLD_500:
            func_001C2408(obj, 500);
            item_getSe(player, 0xDE);
            break;
        case ITEM_GOLD_200:
            func_001C2408(obj, 200);
            item_getSe(player, 0xD4);
            break;
        case 0x3CA:
            item_setGameFlag(36);    /* 0x08000000 of unk588 */
            item_getSe(player, 0xDF);
            break;
        case 0x3CB:
            item_setGameFlag(37);    /* 0x04000000 */
            item_getSe(player, 0xDF);
            break;
        case 0x3CC:
            item_setGameFlag(38);    /* 0x02000000 */
            item_getSe(player, 0xDF);
            break;
        case 0x3CD:
            item_setGameFlag(39);    /* 0x01000000 */
            item_getSe(player, 0xDF);
            break;
        case 0x3EC:
            /* (struct cObj *): the player, then the item, as the sound's object. */
            if (irand() & 1) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xF8, (struct cObj *)player, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xF9, (struct cObj *)player, 0, 0, 0, 0);
            }
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x108, (struct cObj *)self, 0, 0, 0, 0);
            break;
        case 0x3ED:
            if (self->give != 0) {
                /* (char *): it takes the hit volume as bytes */
                cDamageUnit_SetDamageCollFlashActive((char *)self->give, 1, 3);
            }
            SetEffectPos(0, 0x12, 0, cGameObj_vLockOn(obj), 1.0f, -1);
            /* (struct cObj *): the item is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (struct cObj *)self, 0, 0, 0, 0);
            break;
        }
        D_007474A0.unk610 = self->base.actorId;
        self->base.unk568 = 5;
        self->base.step++;
        /* fall through */
    case 5:
        self->base.rot.y += 0.5235988f;
        self->base.rot.y = Adjust_theta(self->base.rot.y);
        if (self->base.unk568 != 0) {
            self->base.unk568--;
            self->base.pos->y += 0.2f;
        }
        item_fadeOut(self);
        break;
    case 6:
        self->base.unk56A = irand() % 30 + 30;
        self->base.step++;
        break;
    case 10: {
        int frame[3];                   /* cOmBase_childAt's dead count store (0x1C1B28) */

        if (cOmBase_childAt(&self->base, frame, 1) != 0) {
            cOmBase_childAt(&self->base, frame, 1)->rot.x += -0.17453292f;
            if (cOmBase_childAt(&self->base, frame, 1)->rot.x < -1.5707964f) {
                cOmBase_childAt(&self->base, frame, 1)->rot.x = -1.5707964f;
                self->base.step++;
            }
        } else {
            self->base.step++;
        }
        break;
    }
    case 11: {
        cGameObj *item = 0;
        int id;

        /* (struct cObj *): the item is the sound's object; it starts with cObj. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFA, (struct cObj *)self, 0, 0, 0, 0);
        id = self->base.dropItem;
        if (id < 0x900) {
            item = cEmManage_CreateItem(&D_005864F0, self->base.pos, id, 0);
            self->base.step++;
        } else if (id < 0x940) {
            if (cCoreSave_ckGodReel(&D_00569B70, id - 0x900) == 1) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, ITEM_GOLD_1000, 0);
                self->base.step++;
            } else {
                self->base.step = 20;
            }
        } else if (id < 0xA00) {
            if (id == 0x9C2) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D2, 0);
            }
            self->base.step++;
        } else if (id < 0xB00) {
            if (cCoreSave_getSkill(&D_00569B70, id - 0xA00) >= 0) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, ITEM_GOLD_1000, 0);
                self->base.step++;
            } else {
                self->base.step = 20;
            }
        }
        if (item != 0) {
            /* (cOmEntry *): CreateItem makes an item object, returned as its cGameObj. */
            cOmEntry *made = (cOmEntry *)item;

            if (item_stateBit(self->state, 0) == 1) {
                made->state |= OMENTRY_SCR_CHECK;
            } else {
                made->state &= ~OMENTRY_SCR_CHECK;
            }
            if (item_stateBit(self->state, 2) == 1) {
                made->state |= OMENTRY_RANGE_LONG;
            } else {
                made->state &= ~OMENTRY_RANGE_LONG;
            }
        }
        break;
    }
    case 12:
        self->unk660 = 1;
        cOmBase_setScrSollEnable(&self->base, 0);
        self->unk675 = 1;
        item_fadeOut(self);
        break;
    case 20:
        self->reel = 0;
        /* (cOmBase *): the reel object (actor 0x3C6 or 0x3C7) is a cOm. */
        if (self->base.dropItem < 0x940) {
            self->reel = (cOmBase *)CreateObj(0x3C7, 0xFFFF);
        } else {
            self->reel = (cOmBase *)CreateObj(0x3C6, 0xFFFF);
        }
        if (self->reel != 0) {
            {
                cGameObjVt *vt = cGameObj_vt((cGameObj *)self->reel);

                /* (char *): a delta is in bytes */
                vt->initial((char *)self->reel + vt->initialDelta);
            }
            self->reel->flags2 &= ~COMBASE_FLAG_HIDDEN;
            {
                cVtEnt *set = &self->reel->vtable[14];      /* as in step 1 (0x1C1E70) */

                /* (SetPosFn), (char *): as in step 1 */
                ((SetPosFn)set->pfn)((char *)self->reel + set->delta, cGameObj_vLockOn(obj));
            }
            if (self->base.dropItem < 0x940) {
                self->reel->rot.x = 0.7853982f;
                self->reel->rot.y = -0.7853982f;
            } else {
                self->reel->rot.x = 1.3962634f;
            }
        }
        self->base.unk568 = 30;
        self->base.step++;
        break;
    case 21:
        if (self->base.unk568 < 0) {
            int id = self->base.dropItem;

            if (id < 0x940) {
                id -= 0x900;
                cCoreSave_setGodReel(&D_00569B70, id);
                cCockScroll_OnScroll(&Cockpit->scroll, id, 0);
            } else {
                id -= 0xA00;
                func_002C9B78(&D_005FEC58, id, 1);
                cCockScroll_OnScroll(&Cockpit->scroll, id, 1);
            }
            self->base.step++;
        }
        self->base.unk568--;
        if (self->reel != 0) {
            self->reel->pos->y += 0.18f;
        }
        break;
    case 22:
        self->unk660 = 1;
        cOmBase_setScrSollEnable(&self->base, 0);
        self->unk675 = 1;
        /* item_fadeOut's fade with its own end: at 0.05, wait 120 frames in step 23. */
        if (self->base.tint.w > 1.0f) {
            self->base.tint.w = 1.0f;
        }
        self->base.tint.w -= 0.02f;
        self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        if (self->base.tint.w <= 0.05f) {
            self->base.objFlags |= CMODEL_F_SHOWN;
            self->base.tint.w = 0.0f;
            self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
            self->base.unk568 = 120;
            self->base.step++;
        }
        break;
    case 23:
        if (--self->base.unk568 < 0) {
            if (self->reel != 0) {
                /* (struct cObj *): ReleaseObj takes any object as its cObj. */
                ReleaseObj((struct cObj *)self->reel);
            }
            cGameObj_setPhase(obj, 1, 0, 0);
            cMessage_deleteMessNo(D_003C23A4, 0x30F0);
        }
        break;
    }
    /* (char *): func_001C2378 takes the item as bytes. */
    func_001C2378((char *)self);
}

}
