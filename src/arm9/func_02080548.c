#include "types.h"
#include "nitro_hwreg.h"

extern u8 data_020EE53C[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

void sub_02005d3c(void);
void sub_020065d8(void);
void sub_02006a0c(void);
void sub_0200e81c(void);
void sub_02000df0(void);
void sub_02000f74(void);
void sub_02000efc(void);
void sub_02003b94(s32, u8 *);
void sub_02003a04(s32);
void sub_02000f44(s32);
void sub_02080660(void);
void sub_02080718(void);
void sub_0200ae60(s32);
s32 sub_0200ae9c(s32, u32);
s32 sub_020c6d68(s32, u32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_020820f0(void);
void sub_02080818(void);
s32 sub_02080bac(void);
void sub_020811ac(s32);
void sub_02080b0c(void);
void sub_02006c00(void);
void sub_02000eb0(void);

void func_arm9_02080548(void)
{
    s32 r5;
    s32 r4;
    u32 v;
    u32 old;
    u16 ime;

    sub_02005d3c();
    sub_020065d8();
    sub_02006a0c();
    sub_0200e81c();
    sub_02000df0();
    sub_02000f74();
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    sub_02003b94(1, data_020EE53C);
    sub_02003a04(1);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02000f44(1);
    sub_02080660();
    sub_02080718();
    sub_02003a04(0x40000);
    sub_0200ae60(-1);
    r5 = sub_0200ae9c(0, 0);
    r4 = sub_020c6d68(g_arm9_0218EA0C[0], r5, 4);
    if (r4 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        old = g_arm9_0218EA10[0];
        g_arm9_0218EA10[0] = (v > old) ? v : old;
    }
    sub_0200ae9c(r4, r5);
    sub_020820f0();
    sub_02080818();
    sub_020811ac(sub_02080bac());
    sub_02080b0c();
    sub_02006c00();
    sub_02000eb0();
    reg_GXS_DB_DISPCNT |= 0x10000;
}
