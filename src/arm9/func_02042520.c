#include "types.h"

extern s32 func_arm9_02049880(void);
extern s32 func_arm9_02049800(s32);
extern s32 sub_0203e6cc(s32, s32);
extern void func_arm9_0203E960(s32, s32);

extern u8 g_arm9_0214AFF8[];
extern u8 data_0214B208[];

void func_arm9_02042520(u8 *p)
{
    s32 a;
    s32 c;
    s32 idx;
    u8 *o;

    a = func_arm9_02049880() + *(s32 *)(g_arm9_0214AFF8 + 0x1c);
    c = func_arm9_02049800((s32)p);
    idx = sub_0203e6cc(a, 0);


    (p + c)[5] = idx;
    o = data_0214B208 + idx * 0x88;
    o[4] = *(u16 *)(p + 2);
    if (*(u16 *)(p + 0x20) != 0xffff) {
        *(u16 *)(o + 0x20) = *(u16 *)(p + 0x20);
        *(u16 *)o |= 0x20;
    }
    if (*(u16 *)(p + 0x22) != 0xffff) {
        *(u16 *)(o + 0x22) = *(u16 *)(p + 0x22);
        *(u16 *)o |= 0x40;
    }
    if (*(u16 *)(p + 2) < idx) {
        func_arm9_0203E960(idx, 1);
    }
}
