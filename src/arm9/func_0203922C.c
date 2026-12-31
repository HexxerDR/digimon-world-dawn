#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    u8 *p20;
    s16 h24;
    s16 h26;
    u8 b28;
} Obj0203922C;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u32 g_0213D914[];
extern u8 g_arm9_020396C0[];
extern void sub_0202a610(s32);
extern void sub_0202eb88(s32);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201A154(u8 *, s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0203ab24(s32, s32);
extern void sub_02039dbc(Obj0203922C *);
extern void sub_0203a328(Obj0203922C *);
extern void sub_02067828(void);

void func_arm9_0203922C(void)
{
    Obj0203922C *o;
    u8 *m;
    u32 v;

    sub_0202a610(4);
    sub_0202eb88(9);
    o = (Obj0203922C *)sub_02082320(g_arm9_020396C0, 0x11d);
    o->w10 = 0;
    g_0213D914[1] = (u32)o;
    m = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 0xf4, 4);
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
    o->w1c = (s32)m;
    sub_0201A154(m, 0, 0xf4);
    m = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 0xe, 4);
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
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    o->h24 = 0;
    o->h26 = 0;
    o->b28 = 0xff;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
    sub_0203ab24(0, 2);
    sub_02039dbc(o);
    sub_0203a328(o);
    sub_02067828();
}
