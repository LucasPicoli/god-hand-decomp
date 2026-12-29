/* include/godhand/kagePacket.h - the draw packet of an object's shadow: a GIF header and twelve
 * textured quads. cObjBase.kageWork holds two. */
#ifndef GODHAND_KAGEPACKET_H
#define GODHAND_KAGEPACKET_H

typedef struct KageQuad {
    unsigned long rgbaq;
    unsigned long rgbaq_reg;
    int st[2];
    unsigned long st_reg;
    unsigned long f20;
    unsigned long xyz_reg0;
    int uv0[2];
    unsigned long uv0_reg;
    unsigned long f40;
    unsigned long xyz_reg1;
    int uv1[2];
    unsigned long uv1_reg;
    unsigned long f60;
    unsigned long xyz_reg2;
    float uv2[2];
    unsigned long uv2_reg;
    unsigned long f80;
    unsigned long xyz_reg3;
} KageQuad;                             /* 0x90 */

typedef struct KagePacket {
    unsigned long giftag0;
    int giftag1[2];
    unsigned long regs[14];
    KageQuad v[12];
    unsigned long tail[2];
} KagePacket;                           /* 0x750 */
typedef char KagePacket_size_check[sizeof(KagePacket) == 0x750 ? 1 : -1];

/* Write the packet's constant parts (0015eac8.c). */
void func_0015EAC8(KagePacket *work);

#endif
