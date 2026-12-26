#include "godhand/regTbl.h"

__attribute__((section(".text.remove_relmod")))
int remove_relmod(int key)
{
    unsigned int i;

    for (i = 0; i < D_003F5520.count; i++) {
        if (D_003F5520.ent[i].key == key) {
            D_003F5520.ent[i].a = 0;
            D_003F5520.ent[i].key = 0;
            D_003F5520.ent[i].check = 0;
            return i;
        }
    }
    return -1;
}
