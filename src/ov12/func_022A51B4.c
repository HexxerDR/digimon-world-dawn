#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"
extern void func_ov12_022A5724(void);
extern void func_ov12_022A5A40(void);

extern s32 g_arm9_0218EA0C;
extern u32 g_arm9_0218EA10;
extern s32 g_arm9_022AB700;
extern s32 g_arm9_022AB740;
extern void sub_02081cc4(void);
extern void sub_02081cdc(void);
extern u8 *sub_02082320(s32, s32);
extern s32 sub_020824b8(u8 *);
extern u8 *sub_020c6d68(s32, s32, s32);
extern void sub_020807b4(void);
extern u32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201A154(s32, s32, s32);

void func_ov12_022A51B4(s32 mode) {
    u8 *s;
    u8 *p;
    u32 u;
    sub_02081cc4();
    sub_02081cdc();
    s = sub_02082320((u32)func_ov12_022A5A40, 0x11D);
    *(s32 *)(s + 0x10) = (u32)func_ov12_022A5724;
    g_arm9_022AB700 = sub_020824b8(s);
    g_arm9_022AB740 = (s32)s;
    p = sub_020c6d68(g_arm9_0218EA0C, 324, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x1C) = (s32)p;
    sub_0201A154((s32)p, 0, 0x144);
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xF8) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xFC) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x100) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x104) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x108) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x10C) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x110) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x114) = -1;
    p = sub_020c6d68(g_arm9_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x20) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_arm9_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x24) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_arm9_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x28) = (s32)p;
    sub_0201A154((s32)p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x28) + 4) = -1;
    p = sub_020c6d68(g_arm9_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x2C) = (s32)p;
    sub_0201A154((s32)p, -1, 0x164);
    *(s32 *)(*(u8 **)(s + 0x2C) + 4) = -1;
    *(s32 *)(s + 0x30) = *(s32 *)(s + 0x2C);
    p = sub_020c6d68(g_arm9_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x34) = (s32)p;
    sub_0201A154((s32)p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x34) + 4) = -1;
    p = sub_020c6d68(g_arm9_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x38) = (s32)p;
    sub_0201A154((s32)p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x38) + 4) = -1;
    p = sub_020c6d68(g_arm9_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x4C) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_arm9_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x50) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_arm9_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x54) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_arm9_0218EA0C, 31532, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10) {
            u = g_arm9_0218EA10;
        }
        g_arm9_0218EA10 = u;
    }
    *(s32 *)(s + 0x40) = (s32)p;
    sub_0201A154((s32)p, 0, 0x7B2C);
    *(u16 *)(s + 0x58) = 0;
    *(u16 *)(s + 0x5C) = 0;
    *(s32 *)(s + 0x60) = 0;
    *(s32 *)(s + 0x48) = 0;
    *(s32 *)(s + 0x44) = 1;
    *(s8 *)(s + 0x64) = -1;
    *(s8 *)(s + 0x65) = -1;
    *(s8 *)(s + 0x66) = -1;
    *(s8 *)(s + 0x67) = -1;
    if (mode == 0) {
        s[0x6C] = 2;
    } else if (mode == 1) {
        s[0x6C] = 3;
    } else if (mode == 2) {
        s[0x6C] = 4;
    }
}
