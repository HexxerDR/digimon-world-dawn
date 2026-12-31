#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;
extern s32 g_022A4EE0;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;
extern u8 g_022A52FC[];

void sub_0202a610(s32);
void sub_02081cc4(void);
void sub_02081cdc(void);
void sub_02067828(void);
void sub_0202eb88(s32);
u8 *sub_02082320(void *, s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0201a154(s32, s32, s32);
void sub_022a90c8(u8 *);
void sub_022a8bcc(u16 *);
void sub_022a8c50(u16 *);
void sub_022a8cec(u16 *);
void sub_022a8db0(u16 *);
void sub_022a8f1c(u16 *);
void func_021FC63C(s32, s32);
void sub_022a6ce8(u8 *);
void sub_0204e82c(s32, s32);
void sub_0204e848(s32, s32);
void sub_022a73e8(void);
void sub_022a73a8(void);

void func_ov11_022A4EF4(void)
{
    u8 *o;
    u8 *p;
    u32 k;

    sub_0202a610(2);
    sub_02081cc4();
    sub_02081cdc();
    sub_02067828();
    sub_0202eb88(8);
    o = sub_02082320(g_022A52FC, 0x11d);
    g_022A91C0 = o;
    *(s32 *)(o + 0x10) = (s32)&g_022A4EE0;
    p = sub_020c6d68(g_0218EA0C, 61896, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x28) = p;
    sub_0201a154((s32)p, 0, 0xf1c8);
    sub_022a90c8(o);
    *(s32 *)(*(s32 *)(o + 0x28) + 0x7c) = *(s32 *)(o + 0x28) + 0x13fc;
    sub_022a8bcc((u16 *)(*(s32 *)(o + 0x28) + 0x1c0));
    sub_022a8c50((u16 *)(*(s32 *)(o + 0x28) + 0x7d4));
    sub_022a8cec((u16 *)(*(s32 *)(o + 0x28) + 0xde8));
    sub_022a8db0((u16 *)(*(s32 *)(o + 0x28) + 0x13fc));
    sub_022a8f1c((u16 *)(*(s32 *)(o + 0x28) + 0x1a10));
    p = sub_020c6d68(g_0218EA0C, 16, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x2c) = p;
    k = 4;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
        k--;
    } while (k != 0);
    *(s16 *)(*(s32 *)(o + 0x2c) + 0xc) = 1;
    p = sub_020c6d68(g_0218EA0C, 14, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x30) = p;
    p[0x0] = 0;
    p[0x1] = 0;
    p[0x2] = 0;
    p[0x3] = 0;
    p[0x4] = 0;
    p[0x5] = 0;
    p[0x6] = 0;
    p[0x7] = 0;
    p[0x8] = 0;
    p[0x9] = 0;
    p[0xa] = 0;
    p[0xb] = 0;
    p[0xc] = 0;
    p[0xd] = 0;
    p = sub_020c6d68(g_0218EA0C, 14, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x34) = p;
    p[0x0] = 0;
    p[0x1] = 0;
    p[0x2] = 0;
    p[0x3] = 0;
    p[0x4] = 0;
    p[0x5] = 0;
    p[0x6] = 0;
    p[0x7] = 0;
    p[0x8] = 0;
    p[0x9] = 0;
    p[0xa] = 0;
    p[0xb] = 0;
    p[0xc] = 0;
    p[0xd] = 0;
    func_021FC63C(0x200, -1);
    func_021FC63C(-1, 0x200);
    *(s32 *)(o + 0x20) = -1;
    *(s32 *)(o + 0x38) = -1;
    *(s32 *)(o + 0x3c) = -1;
    *(s32 *)(o + 0x40) = -1;
    *(s32 *)(o + 0x44) = -1;
    o[0x98] = o[0x97] = o[0x96] = o[0x95] = o[0x94] = 0xff;
    o[0x9e] = 0;
    sub_022a6ce8(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    sub_022a73e8();
    sub_022a73a8();
}
