#include "types.h"
#include "ov00_t.h"

typedef struct { u16 a; u16 b; u16 c; u16 d; } R8;
extern u8 D_022066DC[];
extern s16 D_0220671C[];
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204ff5c(u8, s32, R8, s32, s32);
extern s32 sub_0203d440(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void sub_02050304(u8, s32, s16, s16);
extern void sub_02050368(u8, s32, s32);
extern void sub_021fdde8(void *);
extern void sub_021fddb8(void *);

void func_ov00_021FD564(u8 a, s32 b)
{
    u8 buf[0x40];
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204ff5c(a, -1, *(R8 *)(D_022066DC + 0x20), 0, 0);
    sub_02051724(a, 8, 7, 0x14, 2, (void *)sub_0203d440(b + 0x23bb), 0, 0, 0x84);
    sub_02050304(a, 0, 0x30, 0x40);
    sub_02050368(a, 0, D_0220671C[b]);
    sub_021fdde8(buf);
    sub_02051724(a, 0x16, 0xe, 6, 2, buf, 0x4c, 0, 0x8a);
    sub_021fddb8(buf);
    sub_02051724(a, 0x13, 0x11, 8, 2, buf, 0x58, 0, 0x8a);
}
