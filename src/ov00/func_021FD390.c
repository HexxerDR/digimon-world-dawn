#include "types.h"
#include "ov00_t.h"

typedef struct { u16 a; u16 b; u16 c; u16 d; } R8;
typedef struct { u8 pad[5]; s8 kind; } Ent5;
extern u8 D_022066DC[];
extern s16 D_0220671C[];
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern s32 func_ov00_021FA95C(s32);
extern void sub_0204ff5c(u8, s32, R8, s32, s32);
extern s32 sub_0203d4a0(s16, s16);
extern s32 sub_0203d440(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void sub_02050304(u8, s32, s16, s16);
extern void sub_02050368(u8, s32, s32);
extern void sub_021fdde8(void *);
extern void sub_021fddb8(void *);

void func_ov00_021FD390(u8 a, s16 b)
{
    u8 buf[0x20];
    Ent5 *e;
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    e = (Ent5 *)func_ov00_021FA95C(b);
    sub_0204ff5c(a, -1, *(R8 *)(D_022066DC + 0x18), 0, 0);
    if (b != -1) {
        sub_02051724(a, 8, 7, 0x14, 2, (void *)sub_0203d4a0(0x15, b), 0, 0, 0x84);
        sub_02050304(a, 0, 0x30, 0x40);
        sub_02050368(a, 0, D_0220671C[e->kind]);
    } else {
        sub_02051724(a, 6, 6, 0x14, 4, (void *)sub_0203d440(0x23a6), 0, 0, 0x84);
    }
    sub_021fdde8(buf);
    sub_02051724(a, 0x16, 0xe, 6, 2, buf, 0x58, 0, 0x8a);
    sub_021fddb8(buf);
    sub_02051724(a, 0x13, 0x11, 8, 2, buf, 0x64, 0, 0x8a);
}
