#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224a620(s32, s32);
extern void sub_0224a560(s32, s32, s32, s32);
extern void sub_0224a4d8(s32, s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern void sub_020c8628(s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov03_0224AF84(u8 *s, s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 h;
    h = sub_0224a620(a3, 0);
    sub_0224a560(a3, -1, 0, 0);
    sub_0224a4d8(a3, -1, 0, 0xf);
    sub_0224a358(a3, -1, a4);
    sub_020c8628(h, s[0x36], s[0x37], a1, a2, 0, *(u16 *)(s + 0x34), 2);
}
