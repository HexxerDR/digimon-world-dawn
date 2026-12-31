#include "types.h"

extern void sub_020075BC(u8 *, void *, s32);
extern s32 sub_02093AC4(s32);
extern u32 sub_02096030(u8 *);
extern u32 sub_02095FDC(u8);
extern u8 g_arm9_0211BA58[];

void func_arm9_02096084(u32 *a, u8 *b, u32 *out) {
    sub_020075BC(g_arm9_0211BA58 + 0x48, out, 0x58);
    out[1] = a[0];
    out[2] = a[1];
    if (b[0xd0d] >= 6) {
        return;
    }
    b = b + (sub_02093AC4(b[0xd0d]) << 8);
    if (b[0xc0] != 0) {
        out[3] = 0;
        out[4] = sub_02096030(b + 0xc0);
        out[5] = sub_02095FDC(b[0xd0]);
        out[6] = sub_02096030(b + 0xc4);
        out[7] = sub_02096030(b + 0xc8);
        out[8] = sub_02096030(b + 0xcc);
    } else {
        out[3] = 1;
        out[4] = 0;
        out[5] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
    }
}
