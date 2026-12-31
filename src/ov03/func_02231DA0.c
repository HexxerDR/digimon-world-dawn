#include "types.h"

// DWCi_KBlInit (DWC utility UI software keyboard; pokebw2 dwcutilui/keyboard.c template)

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;

typedef struct {
    void *labels[3][4];
    GXOamAttr *charOams[47];
    GXOamAttr *specialOams[4];
    void *buttons[2];
    void *labelNodes[4];
    void *cursor;
    void *task;
    u8 key;
    u8 mode;
    u8 pad11e[3];
    u8 cursorPos;
    u8 pad122;
    u8 backspaceEnabled;
    u8 charsEnabled;
    u8 pad125[3];
} DWCUtilKeyboard;

extern DWCUtilKeyboard *data_02253A3C;
extern u16 data_0224F84C[2];
extern u8 data_0224F840[];
extern u8 data_0224F838[];
extern const u16 data_0224F844[2];
extern u16 *data_02250670[];
extern void func_ov03_02231C5C(void *);

void *sub_0224bb24(s32, s32);
GXOamAttr *sub_0224a998(s32, s32);
void *sub_0224a950(s32, s32, s32);
void sub_0224a560(void *, s32, s32, s32);
void sub_0224a358(void *, s32, s32);
void *sub_0224b4e8(s32, s32, s32, s32, s32 *, s32);
void sub_0224b034(void *, s32, s32, s32, s32, s32, s32, u16 *);
void *sub_0224a6b8(s32, s32, s32);
void *sub_0224cd08(s32, void *, s32, s32);
void sub_02230d20(s32, s32, s32);

static inline void G2_SetOBJEffect(GXOamAttr *oam, s32 effect, s32 affine)
{
    oam->attr01 = (oam->attr01 & ~(0x300 | 0x3e000000)) | effect | (affine << 25);
}

static inline void G2_SetOBJPriority(GXOamAttr *oam, s32 priority)
{
    oam->attr2 = (u16)((oam->attr2 & ~0xc00) | (priority << 10));
}

void func_ov03_02231DA0(void)
{
    u16 rect[4] = { 0, 0, 0, 0 };
    s32 objCount;
    u16 label[2];
    s32 i;
    s32 n;
    s32 j;
    s32 k;

    rect[2] = data_0224F84C[0];
    rect[3] = data_0224F84C[1];
    data_02253A3C = sub_0224bb24(sizeof(DWCUtilKeyboard), 4);
    data_02253A3C->key = 0xff;
    data_02253A3C->cursorPos = 0;
    data_02253A3C->backspaceEnabled = 1;
    data_02253A3C->charsEnabled = 1;
    for (i = 0; i < 47; i++) {
        data_02253A3C->charOams[i] = sub_0224a998(0, 0x34);
        G2_SetOBJEffect(data_02253A3C->charOams[i], 0x200, 0);
        G2_SetOBJPriority(data_02253A3C->charOams[i], 3);
    }
    for (i = 0; i < 4; i++) {
        data_02253A3C->specialOams[i] = sub_0224a998(0, data_0224F840[i]);
        G2_SetOBJEffect(data_02253A3C->specialOams[i], 0x200, 0);
        G2_SetOBJPriority(data_02253A3C->specialOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        data_02253A3C->buttons[i] = sub_0224a950(0, data_0224F838[i], 1);
        sub_0224a560(data_02253A3C->buttons[i], -1, 0x200, 0);
        sub_0224a358(data_02253A3C->buttons[i], -1, 3);
    }
    label[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            void *text = sub_0224b4e8(0, data_0224F844[0], data_0224F844[1], 0, &objCount, 0);

            data_02253A3C->labels[i][j] = text;
            n = j * 12;
            rect[0] = 0;
            for (k = 0; k < 12; k++, rect[0] += 0x12, n++) {
                label[0] = data_02250670[i][n];
                sub_0224b034(data_02253A3C->labels[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, label);
            }
            if (i == 0) {
                data_02253A3C->labelNodes[j] = sub_0224a6b8(0, objCount, 1);
            }
        }
    }
    data_02253A3C->cursor = sub_0224a950(0, 0x40, 1);
    sub_0224a560(data_02253A3C->cursor, -1, 0x200, 0);
    sub_0224a358(data_02253A3C->cursor, -1, 2);
    data_02253A3C->task = sub_0224cd08(0, func_ov03_02231C5C, 0, 0x78);
    sub_02230d20(data_02253A3C->mode, 0, 0xc0);
}
