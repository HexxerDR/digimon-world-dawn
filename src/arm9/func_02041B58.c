#include "types.h"

extern u8 *func_arm9_0203E4F4(void);
extern s32 func_arm9_02049800(s32);
extern void func_arm9_0202EA98(s32);
extern s32 sub_0205ecc8(u16, s32);
extern void sub_0203ec28(u16);
extern s32 sub_0203d528(s32);
extern void sub_0203DB84(s16, s32);

void func_arm9_02041B58(s32 p)
{
    s32 v;
    u16 w;
    func_arm9_0203E4F4();
    v = func_arm9_02049800(p);
    func_arm9_0202EA98(0xc4c);
    w = v;
    if (sub_0205ecc8(w, 1) != 0 && (v < 0x56 || v > 0x8e)) {
        sub_0203ec28(w);
    }
    sub_0203DB84(0, sub_0203d528(v));
}
