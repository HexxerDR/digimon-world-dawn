#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    u8 pad20[6];
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 pad2c[0x3c];
    s8 b68;
    u8 pad69[3];
    s32 w6c;
    s32 w70;
} Obj44918;

typedef struct {
    u8 pad0[2];
    u16 h2;
    u8 pad4[0x14];
    s32 w18;
} Par44918;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 g_arm9_02044A68[];
extern u8 g_arm9_02044B50[];
extern void sub_020537a0(s32);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0203e950(u8);
extern s32 func_arm9_02049800();

void func_arm9_02044918(Par44918 *par)
{
    Obj44918 *o;
    s32 m;
    u32 v;

    sub_020537a0(0x15);
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        par->w18 = par->w18 - 2;
    } else {
        o = (Obj44918 *)sub_02082320(g_arm9_02044A68, 0x107);
        o->w10 = (s32)g_arm9_02044B50;
        o->w1c = 0;
        o->h26 = func_arm9_02049800(par);
        o->h28 = func_arm9_02049800(par);
        o->h2a = func_arm9_02049800(par);
        o->b68 = par->h2;
        m = sub_020c6d68(g_arm9_0218EA0C[0], 0x100, 4);
        if (m != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            v = sub_020807f4();
            if (v <= g_arm9_0218EA10[0]) {
                v = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = v;
        }
        o->w6c = m;
        m = sub_020c6d68(g_arm9_0218EA0C[0], 0x100, 4);
        if (m != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            v = sub_020807f4();
            if (v <= g_arm9_0218EA10[0]) {
                v = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = v;
        }
        o->w70 = m;
        sub_0203e950(par->h2 & 0xff);
    }
    func_arm9_0203EC50((s32)par);
}
