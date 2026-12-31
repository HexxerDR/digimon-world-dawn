#include "types.h"

/* DWC utility UI, software keyboard: disp of dwcutilui/keyboard.c */

typedef struct GXOamAttr {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;
typedef struct DWCUtilKeyboardPoint {
    u16 x;
    u16 y;
} DWCUtilKeyboardPoint;

typedef struct DWCUtilKeyboard {
    void *labels[3][4];
    GXOamAttr *charOams[47];
    GXOamAttr *specialOams[4];
    void *buttons[2];
    void *labelNodes[4];
} DWCUtilKeyboard;

extern DWCUtilKeyboard *data_02253A3C;
extern const DWCUtilKeyboardPoint data_0224F898[47];
extern const DWCUtilKeyboardPoint data_0224F878[4];
extern const DWCUtilKeyboardPoint data_0224F870[2];

void func_ov03_0224AF84(void *text, s32 x, s32 y, void *node, s32 a);
s32 func_02000D40(s32 a, s32 b);
void func_ov03_0224A560(void *cell, s32 idx, s32 effect, s32 affine);
void func_ov03_0224A3CC(void *cell, s32 idx, s32 x, s32 y);
static inline void G2_SetOBJEffect(GXOamAttr *oam, s32 effect, s32 affine)
{
    oam->attr01 = (oam->attr01 & ~(0x300 | 0x3e000000)) | effect | (affine << 25);
}
static inline void G2_SetOBJPosition(GXOamAttr *oam, int x, int y)
{
    oam->attr01 = (oam->attr01 & ~(0x01ff0000 | 0xff)) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov03_02230D20(int mode, int row, int y)
{
    const u8 charCounts[5] = { 12, 12, 12, 11, 0 };
    const u8 specialCounts[5] = { 1, 1, 1, 1, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    int index;
    int i;
    int special;

    index = row * 12;
    for (i = 0; i < charCounts[row]; i++, index++) {
        G2_SetOBJEffect(data_02253A3C->charOams[index], 0, 0);
        G2_SetOBJPosition(data_02253A3C->charOams[index], data_0224F898[index].x, y);
    }
    if (row < 4) {
        func_ov03_0224AF84(data_02253A3C->labels[mode][row], data_0224F898[row * 12].x, y, data_02253A3C->labelNodes[row], 2);
    }
    special = func_02000D40(row + 3, 4);
    for (i = 0; i < specialCounts[row]; i++) {
        G2_SetOBJEffect(data_02253A3C->specialOams[special], 0, 0);
        G2_SetOBJPosition(data_02253A3C->specialOams[special], data_0224F878[special].x, y);
    }
    for (i = 0; i < buttonCounts[row]; i++) {
        func_ov03_0224A560(data_02253A3C->buttons[i], -1, 0, 0);
        func_ov03_0224A3CC(data_02253A3C->buttons[i], -1, data_0224F870[i].x, y);
    }
}