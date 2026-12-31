#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x10];
    void *w10;
    u8 pad14[8];
    u8 *p1c;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    s32 w2c;
    s32 w30;
    u8 pad34[0x14];
    u8 b48;
    u8 b49;
    u8 b4a;
} Obj02078664;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
typedef struct { s32 w0; s32 w4; s32 w8; s32 wc; s32 w10; } G664;
extern G664 g_arm9_02181C38;
extern u8 g_arm9_02079078[];
extern void func_arm9_020787EC(void);
extern void sub_02079ff0(void);
extern void sub_0202eb88(s32);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201A154(u8 *, s32, s32);
extern s32 sub_020306dc(s32);
extern s32 sub_02030714(s32);
extern void sub_0204e848(s32, s32);
extern void sub_020788b8(Obj02078664 *);
extern void sub_02078b5c(void);
extern void sub_02078b7c(void);

void func_arm9_02078664(s32 a)
{
    Obj02078664 *o;
    u8 *m;
    u32 v;

    if (g_arm9_02181C38.w4 != 0) {
        return;
    }
    sub_02079ff0();
    sub_0202eb88(7);
    o = (Obj02078664 *)sub_02082320(g_arm9_02079078, 0x123);
    o->w10 = (void *)func_arm9_020787EC;
    g_arm9_02181C38.w10 = sub_020824b8();
    g_arm9_02181C38.w4 = (s32)o;
    g_arm9_02181C38.wc = 0;
    m = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x17c, 4);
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
    o->p1c = m;
    sub_0201A154(m, 0, 0x17c);
    o->h20 = 0;
    o->h22 = 0;
    o->h24 = 0;
    o->h26 = 0;
    o->h28 = 1;
    o->w30 = a;
    o->w2c = sub_020306dc(a);
    o->b48 = 0xff;
    o->b49 = 0xff;
    o->b4a = 0xff;
    switch (sub_02030714(a)) {
    case 0:
        o->h2a = 4;
        break;
    case 1:
        o->h2a = 0;
        break;
    case 2:
        o->h2a = 1;
        break;
    case 3:
    case 5:
        o->h2a = 2;
        break;
    case 4:
        o->h2a = 3;
        break;
    }
    sub_0204e848(0, 1);
    sub_020788b8(o);
    sub_02078b5c();
    sub_02078b7c();
}
