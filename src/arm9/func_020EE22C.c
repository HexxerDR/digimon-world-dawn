#include "types.h"

typedef struct {
    u16 f00;
    u32 f04;
    u32 f08;
    u8 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u32 f2c;
} Func20EE22CBuf;

s32 sub_0204f510(Func20EE22CBuf *);
u32 sub_020d2e7c(void *);
void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
s32 sub_020cd7fc(s32);
s32 sub_020cd588(u8 *);
u32 sub_020ccfbc(void);
s32 sub_0205014c(u16, s16, s16, u16, s32, s32, s32, s32, u8, s8);

void func_arm9_020EE22C(u8 *obj)
{
    Func20EE22CBuf buf;
    u32 r;
    u32 t;

    buf.f00 = 4;
    buf.f04 = 0;
    buf.f08 = 7;
    buf.f0c = 0;
    buf.f10 = 0;
    buf.f14 = 7;
    buf.f18 = 0x20;
    buf.f1c = 2;
    buf.f20 = 0;
    buf.f22 = 0;
    buf.f24 = 0x40;
    buf.f26 = 0xffff;
    buf.f28 = 0xffff;
    buf.f2c = 0;

    *(u8 *)(obj + 0x33) = sub_0204f510(&buf);
    r = sub_020d2e7c(*(void **)(obj + 0x1c));
    sub_02051724(*(u8 *)(obj + 0x33), 2, 0, 9, 2, (void *)r, 0, 2, 0x84);

    r = sub_020cd7fc(*(s32 *)(*(u8 **)(obj + 0x1c)));
    *(s8 *)(obj + 0x34) = -1;
    if (r != 0) {
        sub_020cd588((u8 *)r);
        t = sub_020ccfbc();
        *(u8 *)(obj + 0x34) = sub_0205014c((u16)t, 0x14, 0x4c, 1, 0, 0, 1, 0, *(u8 *)(obj + 0x33), -1);
    }
    *(s8 *)(obj + 0x35) = -1;
    *(s32 *)(obj + 0x38) = -1;
}
