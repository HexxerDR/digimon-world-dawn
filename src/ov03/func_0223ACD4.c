#include "types.h"

// Relative: DWCi_SceneSetEdit32 (newer dwcutilui, shape 0.82). Name in pokediamond's asm: ov13_0222A190.
// Scene setup for the SSID keyboard screen: allocates the keyboard, loads the SSID on the first field,
// draws the comment and the caret, then changes scene.

typedef struct {
    u32 w0;
    u16 w1;
    u16 pad;
} Ov03Oam;

typedef struct {
    u32 text;
    Ov03Oam *cursor;
    u8 str[0x21];
    u8 length;
} Ov03Kbd;

extern Ov03Kbd *data_02253AD8;
extern u8 data_0224FD6C[];
extern u8 data_0223ABA0[];

s32 sub_0224bb24(s32, s32);
void sub_02233a88(s32 *, s32 *);
void sub_022449d4(u8 *);
u8 sub_0224c8e8(u8 *, s32);
void sub_0223abfc(void);
void sub_02230010(s32);
void sub_0222f9dc(s32, s32, s32);
void sub_0222fc68(s32);
s32 sub_0224b334(s32, s32);
s32 sub_0224a998(s32, s32);
void sub_02233b00(void *);
void sub_0223a540(void);
void sub_0223a5bc(void);

void func_ov03_0223ACD4(void) {
    u8 msgIndices[2];
    s32 field;
    s32 fromList;

    msgIndices[0] = data_0224FD6C[0];
    msgIndices[1] = data_0224FD6C[1];
    data_02253AD8 = (Ov03Kbd *)sub_0224bb24(0x2c, 4);
    sub_02233a88(&field, &fromList);
    if (field == 0) {
        sub_022449d4(data_02253AD8->str);
        data_02253AD8->length = sub_0224c8e8(data_02253AD8->str, 0x20);
    }
    sub_0223abfc();
    sub_02230010(field + 9);
    if (fromList == 1) {
        sub_0222f9dc(0x35, -1, 0);
    } else {
        sub_0222f9dc(msgIndices[field], -1, 0);
    }
    sub_0222fc68(2);
    data_02253AD8->text = sub_0224b334(0, 0);
    data_02253AD8->cursor = (Ov03Oam *)sub_0224a998(0, 0x3e);
    data_02253AD8->cursor->w1 = (data_02253AD8->cursor->w1 & ~0xc00) | 0xc00;
    sub_0223a540();
    sub_0223a5bc();
    sub_02233b00(data_0223ABA0);
}
