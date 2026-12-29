/* sn-2.95.3-136 matched TU. */
#include "godhand/BlackJack.h"
#include "godhand/globals.h"

extern cVec D_00568050;

__attribute__((section(".text.func_001D4B78")))
void func_001D4B78(void *p, int id)
{
    cVec *q;
    cVec *r;

    if (id == 0xFFFF && p != 0) {
        D_00568050.z = D_00568050.y = D_00568050.x = 0.0f;
        D_00568050.w = 1.0f;
        q = D_00568080;
        q->x = -0.25f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        q++;
        q->x = -0.121999994f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        q++;
        q->x = 0.006000012f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        q++;
        q->x = 0.134f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        q++;
        q->x = 0.26200002f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        q++;
        ((cVec *)D_00568060)->x = 0.08f;
        ((cVec *)D_00568060)->y = 0.12f;
        ((cVec *)D_00568060)->z = 0.0f;
        ((cVec *)D_00568060)->w = 1.0f;
        ((cVec *)D_00568070)->x = -0.25f;
        ((cVec *)D_00568070)->y = 0.12f;
        ((cVec *)D_00568070)->z = 0.0f;
        ((cVec *)D_00568070)->w = 1.0f;
        q->x = 0.39000005f;
        q->y = 0.12f;
        q->z = 0.0f;
        q->w = 1.0f;
        ((cVec *)D_005680E0)->x = -0.25f;
        ((cVec *)D_005680E0)->y = -0.05f;
        ((cVec *)D_005680E0)->z = 0.0f;
        ((cVec *)D_005680E0)->w = 1.0f;
        r = D_005680F0;
        r->x = -0.25f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
        r++;
        r->x = -0.121999994f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
        r++;
        r->x = 0.006000012f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
        r++;
        r->x = 0.134f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
        r++;
        r->x = 0.26200002f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
        r++;
        r->x = 0.39000005f;
        r->y = -0.05f;
        r->z = 0.0f;
        r->w = 1.0f;
    }
}
