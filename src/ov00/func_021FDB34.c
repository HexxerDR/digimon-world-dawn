#include "types.h"
#include "ov00_t.h"

typedef struct { u16 a; u16 b; u16 c; u16 d; } R8;
extern u8 D_022066DC[];
extern s16 D_0220671C[];
extern s8 D_02207991[];
extern void sub_02050304(u8, s32, s16, s32);
extern void sub_0204ff5c(u8, s32, R8, s32, s32);
extern s32 sub_0203d440(s16);
extern s32 sub_0203d4a0(s16, s16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void sub_02050368(u8, s32, s32);

void func_ov00_021FDB34(u8 a, s16 b)
{
    u16 buf[0x100];
    s32 i;
    sub_02050304(a, 1, 0, 0);
    sub_0204ff5c(a, -1, *(R8 *)(D_022066DC + 8), 0, 0);
    sub_0204ff5c(a, -1, *(R8 *)(D_022066DC + 0x38), 4, 7);
    sub_02051724(a, 5, 6, 0x16, 2, (void *)sub_0203d440(0x23b9), 0, 0, 0x84);
    if (b != -1) {
        sub_02051724(a, 9, 1, 0x14, 4, (void *)sub_0203d4a0(0x16, b), 0x2c, 2, 0x80);
        sub_02051724(a, 6, 9, 0x14, 0xc, (void *)sub_0203d4a0(0x17, b), 0x7c, 0, 0x80);
        sub_02050304(a, 0, 0x27, 0x29);
        sub_02050368(a, 0, D_0220671C[D_02207991[b * 0x44]]);
    } else {
        for (i = 0; i < 0x28; i++) {
            buf[i] = 0x18;
        }
        buf[i] = 0xffff;
        sub_02051724(a, 9, 2, 0x14, 2, buf, 0x2c, 2, 0x80);
        for (i = 0; i < 6; i++) {
            sub_02051724(a, 6, 9 + i * 2, 0x14, 2, buf, 0x54, 2, 0x80);
        }
    }
}
