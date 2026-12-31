#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u16 h24;
    u8 pad26[0xa];
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3c[0xe];
    s16 h4a;
    s16 h4c;
    s16 h4e;
} O0202D068;

extern s32 g_arm9_021699F0;
extern char g_arm9_0202D24C[];
extern O0202D068 *sub_02082320(char *, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void func_arm9_0203D840(u32, s32);
extern s32 sub_020824b8(O0202D068 *);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u16 g_02134A40[];

s32 func_arm9_0202D068(u16 p1, s32 p2, s32 p3, s32 p4, s16 p5, s16 p6, s16 p7)
{
    O0202D068 *o;
    s32 r;
    u32 u;

    if (g_arm9_021699F0 != 0) {
        return 0;
    }
    o = sub_02082320(g_arm9_0202D24C, 0x120);
    o->w1c = 0;
    o->w20 = 0;
    o->h24 = p1;
    o->w30 = p2;
    o->w34 = p3;
    o->w38 = p4;
    o->h4a = p5;
    o->h4c = p6;
    o->h4e = p7;
    if (p3 == 0 || p4 == 0) {
        o->h24 = o->h24 | 8;
    }
    if (p2 == 0) {
        o->h24 = o->h24 | 0x10;
    }
    if ((o->h24 & 0x10) == 0) {
        r = sub_020c6d68(g_arm9_0218EA0C[0], 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        o->w30 = r;
        func_arm9_0203D840(p2, r);
    }
    if ((o->h24 & 8) == 0) {
        r = sub_020c6d68(g_arm9_0218EA0C[0], 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        o->w34 = r;
        r = sub_020c6d68(g_arm9_0218EA0C[0], 0x200, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_arm9_0218EA10[0]) {
                u = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = u;
        }
        o->w38 = r;
        func_arm9_0203D840(p3, o->w34);
        func_arm9_0203D840(p4, o->w38);
    }
    g_02134A40[0] = 0;
    r = sub_020824b8(o);
    g_arm9_021699F0 = r;
    return r;
}
