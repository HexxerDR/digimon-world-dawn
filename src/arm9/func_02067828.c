#include "types.h"

extern void sub_0201A154(u8 *, s32, s32);
extern u8 *sub_02082320(char *, s32);
extern char data_02067C74[];
typedef struct {
    s8 b0;
    s8 b1;
    s16 h2;
    s32 w4;
    s32 w8;
    u8 padc[0x2c8 - 0xc];
    s32 w2c8;
} G02067828;

extern G02067828 g_arm9_0217EA10;
extern u8 g_arm9_0217EAAC[];
extern u8 g_arm9_0217EA5C[];
extern s32 g_arm9_0217F258[];
extern s32 g_arm9_0218099C[];
extern s32 g_arm9_0217F0E8[];
extern s32 g_arm9_0217EE10[];
extern s32 g_arm9_0217F9A0[];
extern s32 g_arm9_0217ED74[];
extern s32 g_arm9_0217EEE8[];
extern s32 g_arm9_0217ECDC[];
extern s32 g_arm9_0217EFC0[];
extern s32 g_arm9_0217EBE0[];
extern s32 g_arm9_0217F5C0[];
extern s32 g_arm9_0217EB0C[];
extern s32 g_arm9_0217FE7C[];
extern s32 g_arm9_021803F0[];
extern s32 g_arm9_0217EB74[];
extern s32 g_arm9_0217EC5C[];

void func_arm9_02067828(void)
{
    s32 i;
    u8 *b;
    u8 *r;

    g_arm9_0217EA10.h2 = g_arm9_0217EA10.h2 + 1;
    if (g_arm9_0217EA10.w4 != 0) {
        return;
    }

    sub_0201A154(g_arm9_0217EAAC, -1, 0x60);
    b = g_arm9_0217EAAC;
    for (i = 0; i < 8; i++) {
        *b = 0;
        b += 0xc;
    }

    sub_0201A154(g_arm9_0217EA5C, -1, 0x50);
    b = g_arm9_0217EA5C;
    for (i = 0; i < 8; i++) {
        b[2] = 0;
        b += 0xa;
    }

    __clear(g_arm9_0217F258, 0x368);
    __clear(g_arm9_0218099C, 0x5e8);
    __clear(g_arm9_0217F0E8, 0x170);
    __clear(g_arm9_0217EE10, 0xd8);
    __clear(g_arm9_0217F9A0, 0x4dc);
    __clear(g_arm9_0217ED74, 0x9c);
    __clear(g_arm9_0217EEE8, 0xd8);
    __clear(g_arm9_0217ECDC, 0x98);
    __clear(g_arm9_0217EFC0, 0x128);
    __clear(g_arm9_0217EBE0, 0x7c);
    __clear(g_arm9_0217F5C0, 0x3e0);
    __clear(g_arm9_0217EB0C, 0x68);
    __clear(g_arm9_0217FE7C, 0x574);
    __clear(g_arm9_021803F0, 0x1e4);
    __clear(g_arm9_0217EB74, 0x6c);
    __clear(g_arm9_0217EC5C, 0x80);
    g_arm9_0217EA10.w2c8 = -1;

    for (i = 0; i < 5; i++) {
        g_arm9_0217EC5C[0x19 + i] = -1;
    }

    for (i = 0; i < 8; i++) {
        ((u16 *)g_arm9_0217EC5C)[i] = 0xffff;
    }

    g_arm9_0217EA10.b0 = -1;
    g_arm9_0217EA10.b1 = -1;
    g_arm9_0217EA10.w8 = -1;

    r = sub_02082320(data_02067C74, 0x11e);
    g_arm9_0217EA10.w4 = (s32)r;
    ((s32 *)r)[4] = 0;
}
