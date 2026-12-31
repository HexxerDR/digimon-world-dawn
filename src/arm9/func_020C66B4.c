#include "types.h"

extern u8 g_arm9_021F764C[];

u8 *sub_020C3D34(s32);
s32 sub_020C4590(s32, s32, void (*)(void), u8 *, s32);
void sub_020C64BC(u8 *);
void sub_020C61F0(void);

s32 func_arm9_020C66B4(s32 sel)
{
    s32 i;
    s32 j;
    s32 size;
    s32 h;
    u8 *rec;
    u8 *base;

    base = g_arm9_021F764C;
    for (i = 0; i < 4; i++) {
        rec = sub_020C3D34(i);
        if (rec != 0) {
            base[0x124] = rec[0];
            for (j = 0; j < rec[0]; j++) {
                (base + j)[0x126] = (rec + j)[1];
            }
            if (sel != 0) {
                size = base[0x124] << 11;
                h = sub_020C4590(sel, size, sub_020C61F0, base, 0);
                if (h == 0) {
                    return 0;
                }
                sub_020C64BC(base);
                *(s32 *)(base + 0x12c) = h;
                *(s32 *)(base + 0x130) = size;
            }
        }
        base += 0x170;
    }
    return 1;
}
