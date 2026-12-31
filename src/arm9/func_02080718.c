#include "types.h"

extern u32 sub_02005D8C(u32, u32, u32);
extern u32 sub_02006058(u32);
extern u32 sub_0200606C(u32);
extern u32 sub_020C6DB8(u32, u32, u32);
extern u32 sub_020C6D00(u32);
extern u32 data_0218EA0C[];

void func_arm9_02080718(void) {
    u32 a;
    u32 b;
    u32 r4;
    u32 v;
    u32 size;
    u32 t;
    u32 u;

    a = sub_02005D8C(0, 0x400, 0x10);
    r4 = sub_02006058(0);
    v = sub_0200606C(0);
    size = (v & ~0xf) - ((r4 + 0xf) & ~0xf);
    b = sub_02005D8C(0, size, 0x10);
    t = sub_020C6DB8(a, 0x400, 0);
    data_0218EA0C[4] = t;
    u = sub_020C6DB8(b, size, 0);
    data_0218EA0C[0] = u;
    v = sub_020C6D00(u);
    data_0218EA0C[2] = v;
    data_0218EA0C[1] = 0;
}
