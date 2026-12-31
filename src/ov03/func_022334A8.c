#include "types.h"

typedef struct Pos022334A8 {
    u16 x;
    u16 y;
} Pos022334A8;

typedef struct Size022334A8 {
    u16 w;
    u16 h;
} Size022334A8;

typedef struct Rect022334A8 {
    Pos022334A8 pos;
    Size022334A8 size;
} Rect022334A8;

typedef struct Text022334A8 {
    u16 msg;
    u16 pad;
} Text022334A8;

typedef struct Oam022334A8 {
    u32 attr01;
    u16 attr2;
} Oam022334A8;

typedef struct Work022334A8 {
    void *canvas[4];        /* 0x00 */
    Oam022334A8 *key[10];   /* 0x10 */
    Oam022334A8 *cursor[2]; /* 0x38 */
    void *arrow[2];         /* 0x40 */
    void *label[4];         /* 0x48 */
    void *frame;            /* 0x58 */
    void *task;             /* 0x5C */
    u8 b60;
    u8 pad61[2];
    u8 b63;
    u8 pad64[2];
    u8 b66;
    u8 b67;
    u8 b68;
} Work022334A8;

extern Work022334A8 *data_02253A40;
extern const Rect022334A8 data_0224FB3C;
extern const Size022334A8 data_0224FB14;
extern const Size022334A8 data_0224FB18;
extern const u8 data_0224FB00[];
extern const u8 data_0224FB04[];
extern const u16 data_0224FB60[];

void func_ov03_02233364(void);
void *sub_0224bb24(u32 size, s32 align);
Oam022334A8 *sub_0224a998(s32 screen, u32 id);
void *sub_0224a950(s32 screen, u32 id, s32 a);
void sub_0224a560(void *obj, s32 a, s32 b, s32 c);
void sub_0224a358(void *obj, s32 a, s32 b);
void *sub_0224b4e8(s32 a, u32 w, u32 h, s32 b, void **image, s32 c);
void sub_0224b034(void *canvas, u32 x, u32 y, u32 w, u32 h, s32 a, u32 b, Text022334A8 *text);
void *sub_0224a6b8(s32 a, void *image, s32 b);
void *sub_0224cd08(s32 a, void (*func)(void), s32 b, s32 c);
void sub_022326b0(s32 a, s32 b);

#define OAM_SETUP(oam)                                              \
    {                                                               \
        (oam)->attr01 = ((oam)->attr01 & 0xc1fffcff) | 0x200;       \
        (oam)->attr2 = ((oam)->attr2 & ~0xc00) | 0xc00;             \
    }

void func_ov03_022334A8(void)
{
    Rect022334A8 rect = data_0224FB3C;
    void *image;
    Text022334A8 text;
    s32 i;
    s32 id;
    s32 j;

    rect.size = data_0224FB14;
    data_02253A40 = sub_0224bb24(sizeof(Work022334A8), 4);
    data_02253A40->b60 = 0x1f;
    data_02253A40->b63 = 0;
    data_02253A40->b66 = 1;
    data_02253A40->b67 = 1;
    data_02253A40->b68 = 1;

    for (i = 0; i < 10; i++) {
        data_02253A40->key[i] = sub_0224a998(0, 0x36);
        OAM_SETUP(data_02253A40->key[i]);
    }
    for (i = 0; i < 2; i++) {
        data_02253A40->cursor[i] = sub_0224a998(0, data_0224FB00[i]);
        OAM_SETUP(data_02253A40->cursor[i]);
    }
    for (i = 0; i < 2; i++) {
        data_02253A40->arrow[i] = sub_0224a950(0, data_0224FB04[i], 1);
        sub_0224a560(data_02253A40->arrow[i], -1, 0x200, 0);
        sub_0224a358(data_02253A40->arrow[i], -1, 3);
    }
    text.pad = 0;
    for (i = 0; i < 4; i++) {
        data_02253A40->canvas[i] = sub_0224b4e8(0, data_0224FB18.w, data_0224FB18.h, 0, &image, 0);
        id = i * 3;
        rect.pos.x = 0;
        for (j = 0; j < 3; j++, id++, rect.pos.x += 0x20) {
            text.msg = data_0224FB60[id];
            sub_0224b034(data_02253A40->canvas[i], rect.pos.x, rect.pos.y, rect.size.w, rect.size.h, 2, 0x480, &text);
        }
        data_02253A40->label[i] = sub_0224a6b8(0, image, 0);
    }
    data_02253A40->frame = sub_0224a950(0, 0x44, 1);
    sub_0224a560(data_02253A40->frame, -1, 0x200, 0);
    sub_0224a358(data_02253A40->frame, -1, 2);
    data_02253A40->task = sub_0224cd08(0, func_ov03_02233364, 0, 0x78);
    sub_022326b0(0, 0xc0);
}