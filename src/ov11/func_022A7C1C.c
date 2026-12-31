#include "types.h"
#include "ov11_y.h"

void sub_02051bc4(s32);
void sub_0201a154(s32, s32, s32);
s32 sub_0203df2c(s32);
s32 sub_0203d720(s16);
void sub_0203db84(s16, s32);
s32 sub_0203c5e8(s32);
void sub_020529ac(void);
u8 *sub_0204a05c(s32);
void sub_02051330(u8 *);
void sub_02052a0c(u8 *, s32, s32, u16);
void sub_020525b0(u8 *, s32, s16, s16);
void sub_020529c4(void);

typedef struct {
    s32 f0; s16 f4; u8 p6[4]; s16 fa; s16 fc; u8 pe[4]; s16 f12; s16 f14; u8 p16[6]; u8 *f1c; u8 *f20;
} S022A7D24;

void func_ov11_022A7C1C(u8 *obj)
{
    u8 *base;
    s32 h;
    S022A7D24 *s;

    base = *(u8 **)(obj + 0x28);
    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4((s32)(base + 0x2194));
        sub_0201a154(*(s32 *)(obj + 0x28) + 0x2194, 0, 0x28);
    }
    sub_0203db84(0, sub_0203d720(*(s32 *)(obj + 0x20)));
    h = sub_0203c5e8(sub_0203df2c(0x18));
    sub_020529ac();
    base = *(u8 **)(obj + 0x28);
    s = (S022A7D24 *)(base + 0x2194);
    s->f4 = 2;
    s->fa = 1;
    s->fc = 2;
    s->f12 = 0x17;
    s->f14 = 4;
    s->f1c = sub_0204a05c(0xb80);
    s->f20 = sub_0204a05c(0xb8);
    s->f0 = 0;
    sub_02051330((u8 *)s);
    sub_02052a0c((u8 *)s, h, 0, 0x270f);
    sub_020525b0((u8 *)s, 2, 1, obj[0x96]);
    sub_020529c4();
}
