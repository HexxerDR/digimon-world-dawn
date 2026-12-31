#include "types.h"

/* DWC utility UI, ten-key pad: disp of dwcutilui/keyboard10.c */

typedef struct GXOamAttr {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;
typedef struct DWCUtilMenuPosition {
    u16 x;
    u16 y;
} DWCUtilMenuPosition;

typedef struct DWCUtilMenu {
    void *rows[4];
    GXOamAttr *keyOams[10];
    GXOamAttr *arrowOams[2];
    void *buttons[2];
    void *rowNodes[4];
} DWCUtilMenu;

extern DWCUtilMenu *data_02253A40;
extern const DWCUtilMenuPosition data_0224FB7C[10];
extern const DWCUtilMenuPosition data_0224FB44[2];
extern const DWCUtilMenuPosition data_0224FB4C[2];

void func_ov03_0224AF84(void *text, s32 x, s32 y, void *node, s32 a);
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

void func_ov03_022326B0(int row, int y)
{
    const u8 keyCounts[5] = { 3, 3, 3, 1, 0 };
    const u8 arrowCounts[5] = { 0, 0, 0, 2, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    int key = row * 3;
    int i;

    for (i = 0; i < keyCounts[row]; i++) {
        G2_SetOBJEffect(data_02253A40->keyOams[key], 0, 0);
        G2_SetOBJPosition(data_02253A40->keyOams[key], data_0224FB7C[key].x, y);

        key++;
    }
    if (row < 4) {
        func_ov03_0224AF84(data_02253A40->rows[row], data_0224FB7C[row * 3].x, y, data_02253A40->rowNodes[row], 2);
    }
    for (i = 0; i < arrowCounts[row]; i++) {
        G2_SetOBJEffect(data_02253A40->arrowOams[i], 0, 0);
        G2_SetOBJPosition(data_02253A40->arrowOams[i], data_0224FB44[i].x, y);

    }
    for (i = 0; i < buttonCounts[row]; i++) {
        func_ov03_0224A560(data_02253A40->buttons[i], -1, 0, 0);
        func_ov03_0224A3CC(data_02253A40->buttons[i], -1, data_0224FB4C[i].x, y);
    }
}