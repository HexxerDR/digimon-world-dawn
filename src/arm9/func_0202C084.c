#include "types.h"

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} OamAttr_0202C084;

typedef struct {
    u16 num;
    u16 pad;
    OamAttr_0202C084 *attrs;
} Cell_0202C084;

extern u16 g_arm9_02100A40[4][4];
extern u16 g_arm9_02100A28[4][4];

s32 func_arm9_0202C084(u8 *sprite, s32 px, s32 py)
{
    OamAttr_0202C084 *oam;
    Cell_0202C084 *cell;
    u16 attr0;
    long x; /* changed in place, fn+0x5c..0x8c: r6 is x and left, r7 is y and top */
    long y;
    u16 attr1;
    s32 shape;
    s32 size;
    u16 width;
    u16 height;
    s32 i;

    if (sprite == NULL) {
        return 0;
    }
    cell = *(Cell_0202C084 **)(*(u8 **)(sprite + 0x4c) + 0x2c);
    for (i = 0; i < cell->num; i++) {
        oam = &cell->attrs[i];
        attr0 = oam->attr0;
        attr1 = oam->attr1;
        y = attr0 & 0xFF;
        if (y & 0xFF80) {
            y |= ~0x7F;
        }
        y += *(s16 *)(sprite + 6);
        x = attr1 & 0x1FF;
        if (x & 0xFF00) {
            x |= ~0xFF;
        }
        x += *(s16 *)(sprite + 2);
        shape = attr0 >> 14;
        size = attr1 >> 14;
        width = g_arm9_02100A40[shape][size];
        height = g_arm9_02100A28[shape][size];
        if (px >= x && py >= y && px < x + width && py < y + height) {
            break;
        }
    }
    return i != cell->num;
}



