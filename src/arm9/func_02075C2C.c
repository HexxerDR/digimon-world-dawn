#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x10];
    void *w10;
    u8 pad14[8];
    s16 h1c;
    u8 pad1e[2];
    u8 *p20;
    u8 *p24;
    s32 w28;
    u8 pad2c[0xc];
    s16 h38;
    s16 h3a;
    s16 h3c;
    s16 h3e;
    s16 h40;
    s16 h42;
    s32 w44;
    s32 w48;
    s32 w4c;
} Obj02075C2C;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern s32 g_arm9_02181C08[];
extern u8 g_arm9_02075EE0[];
extern void func_arm9_02075DD0(void);
extern void sub_02049a70(void);
extern void sub_0202eb88(s32);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201A154(u8 *, s32, s32);
extern s32 sub_0204b8e4(u8, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204e82c(s32, s32);

void func_arm9_02075C2C(void)
{
    Obj02075C2C *o;
    u8 *m;
    u32 v;

    sub_02049a70();
    sub_0202eb88(9);
    o = (Obj02075C2C *)sub_02082320(g_arm9_02075EE0, 0x11d);
    g_arm9_02181C08[3] = sub_020824b8();
    g_arm9_02181C08[2] = (s32)o;
    o->w10 = (void *)func_arm9_02075DD0;
    m = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x88, 4);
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
    o->p20 = m;
    sub_0201A154(m, 0, 0x88);
    m = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 4, 4);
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
    o->p24 = m;
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    o->h1c = 0;
    o->w28 = -1;
    o->h38 = sub_0204b8e4(2, 0x80);
    o->h3a = sub_0204b8e4(2, 10);
    o->h3c = sub_0204b8e4(2, 0xe4);
    o->h3e = sub_0204b8e4(2, 0x12);
    o->h40 = sub_0204b8e4(2, 0x80);
    o->h42 = sub_0204b8e4(2, 0x80);
    o->w44 = 0;
    o->w48 = 0;
    o->w4c = 0;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
}
