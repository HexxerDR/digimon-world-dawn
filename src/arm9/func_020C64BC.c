#include "types.h"

void func_arm9_02005B98(u8 *p);
void sub_020c37e8(u8 *p);
void sub_020c6450(u8 *p);
void sub_02005b28(u8 *p);
extern u8 g_arm9_021F7628[];
extern u8 *data_021F6D9C;

void func_arm9_020C64BC(u8 *o)
{
    u8 *p;
    void (*fp)(u8 *);

    func_arm9_02005B98(g_arm9_021F7628);
    p = data_021F6D9C;
    if (p != 0) {
        func_arm9_02005B98(p + 0x4c8);
    }
    if (((s32)(*(u32 *)(o + 0x110) << 30) >> 31) != 0) {
        sub_020c37e8(o);
    }
    if (((s32)(*(u32 *)(o + 0x110) << 31) >> 31) != 0) {
        fp = *(void (**)(u8 *))(o + 0x16c);
        fp(o);
    }
    sub_020c6450(o);
    sub_02005b28(g_arm9_021F7628);
    p = data_021F6D9C;
    if (p != 0) {
        sub_02005b28(p + 0x4c8);
    }
}
