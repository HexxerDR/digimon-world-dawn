#include "types.h"
#include "ov06_v.h"

typedef struct { u8 a, b, c, d; } B4;
typedef struct { B4 q0, q1, q2, q3; } G022902CC;
typedef struct { u8 pad0[0x24]; u32 f24; u8 pad28[4]; s32 f2c; u8 pad30; u8 f31; u8 pad32[0x1a]; s32 f4c; } O022902CC;
extern G022902CC g_02297e6c;
extern u8 g_021393dc[];
extern void sub_0207ac54(void);
extern s32 sub_020cd308(s32);
extern s32 sub_020d2c94(s32, s32, B4, s32);
extern s32 sub_020cd5f4(s32);
extern s32 sub_020cd5dc(s32);
extern u16 *sub_0203d86c(s32, s32, u16 *, s32);
extern s32 sub_020cda84(s32, void *);
extern s32 sub_020cda6c(s32);
extern s32 sub_020cd588(s32);
extern s32 sub_020ccfbc(void);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d320(s32, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern s32 sub_0203deb4(s32);

void func_ov06_022902CC(O022902CC *o)
{
    s32 acc;
    B4 a;
    B4 b;
    u16 buf1[8];
    u16 buf2[8];
    u16 *p;
    acc = 0;
    if (o->f2c != 0) {
        s32 v1;
        s32 v2;
        if (o->f4c >= 0) {
            sub_0207ac54();
            o->f4c = -1;
        }
        acc = sub_020cd308(o->f2c);
        acc = sub_020d2c94(acc, 4, g_02297e6c.q3, 0);
        v1 = sub_020cd5f4(o->f2c);
        v2 = sub_020cd5dc(o->f2c);
        p = sub_0203d86c(v1, 1, buf1, 0);
        *p++ = 0xB;
        p = sub_0203d86c(v2, 1, p, 0);
        *p = 0xFFFF;
        acc = sub_020d2c94((s32)buf1, 2, g_02297e6c.q2, acc);
        v1 = sub_020cda84(o->f2c, g_021393dc);
        v2 = sub_020cda6c(o->f2c);
        p = sub_0203d86c(v1, 2, buf2, 0);
        *p++ = 0xB;
        p = sub_0203d86c(v2, 2, p, 0);
        *p = 0xFFFF;
        acc = sub_020d2c94((s32)buf2, 2, g_02297e6c.q1, acc);
        sub_020cd588(o->f2c);
        o->f4c = sub_0207a944(sub_020ccfbc(), 0xC, 0x1C, o->f24, 0);
        sub_0207d320(o->f4c, 1);
        sub_0207d260(o->f4c, 1);
    } else {
        sub_0204a8e0(o->f31, 0, 0, 0xB, 0x14, 0);
    }
    a = g_02297e6c.q0;
    b = g_02297e6c.q0;
    acc = sub_020d2c94(sub_0203deb4(0x101), 0, a, acc);
    b.b += b.d;
    acc = sub_020d2c94(sub_0203deb4(0x102), 0, b, acc);
    b.b += b.d;
    acc = sub_020d2c94(sub_0203deb4(0x103), 0, b, acc);
    b.b += b.d;
    b.b += b.d;
    sub_020d2c94(sub_0203deb4(0x104), 0, b, acc);
}
