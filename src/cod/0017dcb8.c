/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl21.h"

/* Build the nine collision boards on the object's matrix: four of width - 0.25 and four of
 * width + 1.2 further out, each set a quarter turn apart, and one more of width - 0.5 square.
 * width and step are held in variables. For width, retail subtracts and adds at run time from one
 * register (sub.s 0x17DDCC, add.s 0x17DE7C, sub.s 0x17DF0C), where literals would be folded.
 * For step, pi/2 is loaded once before both loops (0x17DD48), while the literals both loops use
 * are loaded before each (1.0 at 0x17DD50 and 0x17DE34). The variables and their names are our
 * guess. */
__attribute__((section(".text.cOl21_createShapes")))
void cOl21_createShapes(cOl21 *self)
{
    cOl21Faces faces = D_00421F00;
    cVec ofs;
    cVec rot;
    int i;
    float width = 4.2f;
    float step = 1.57079637f;

    for (i = 0; i < 4; i++) {
        cVec_set4(&ofs, 0.0f, 1.0f, -1.8499999f, 1.0f);
        cVec_set4(&rot, 0.0f, step * i - 3.14159274f, 0.0f, 1.0f);
        self->shape[i] = func_0012E990(&D_005CAE50, self, self->base.mtx, &ofs, &rot,
                                       &faces.face[0], width - 0.25f, 2.0f);
    }
    for (i = 0; i < 4; i++) {
        cVec_set4(&ofs, 0.0f, 1.0f, -2.6999998f, 1.0f);
        cVec_set4(&rot, 0.0f, step * i - 3.14159274f, 0.0f, 1.0f);
        self->shape[i + 4] = func_0012E990(&D_005CAE50, self, self->base.mtx, &ofs, &rot,
                                           &faces.face[0], width + 1.2f, 2.0f);
    }
    /* the two vectors swap roles for the last body */
    cVec_set4(&ofs, -1.57079637f, 0.0f, 0.0f, 1.0f);
    cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
    self->shapeExtra = func_0012E990(&D_005CAE50, self, self->base.mtx, &rot, &ofs,
                                     &faces.face[1], width - 0.5f, width - 0.5f);
}
