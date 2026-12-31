#include "types.h"
#include "ov11_y.h"

typedef struct {
    u8 f0; u8 p1; u16 f2; u16 f4; u16 f6; u16 f8; u8 pa[2]; s32 fc;
    u16 f10; u16 f12; u16 f14; u16 f16; u8 p18[0xa]; u16 f22; u16 f24; u16 f26; u16 f28; u16 f2a; u8 f2c;
} S022A7AC4;

void sub_02007528(void *, u8, s32);
void sub_02030d44(s32, s32);
void sub_02069768(s32, void *);

void func_ov11_022A7AC4(u8 *obj)
{
    S022A7AC4 s;

    sub_02007528(&s, 0, 0x30);
    if (*(s32 *)(obj + 0x20) >= 0) {
        sub_02030d44(*(s32 *)(obj + 0x20), *(s32 *)(obj + 0x28) + 0x21bc);
        *(u8 *)(*(s32 *)(obj + 0x28) + 0x21d7) = 0xff;
        *(u8 *)(*(s32 *)(obj + 0x28) + 0x21d9) = 0xff;
    }
    s.fc = (*(s32 *)(obj + 0x20) >= 0) ? *(s32 *)(obj + 0x28) + 0x21bc : 0;
    s.f0 = obj[0x94];
    s.f2 = 1;
    s.f4 = 5;
    s.f6 = 1;
    s.f8 = 1;
    s.f10 = 0;
    s.f12 = 1;
    s.f14 = 2;
    s.f16 = 0xe;
    s.f24 = 2;
    s.f26 = 1;
    s.f28 = 2;
    s.f2a = 1;
    s.f22 = 2;
    s.f2c = 0;
    sub_02069768(0, &s);
}

