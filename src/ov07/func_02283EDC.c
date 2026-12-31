#include "types.h"
extern u8 data_021357c8[];
extern void func_ov07_02284308(void);

extern void *g_022A4780;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;
extern void func_022843D0(void);

void sub_0202A610(s32);
void sub_0202EB88(s32);
u8 *sub_02082320(void (*)(void), s32);
u8 *sub_020C6D68(s32, s32, s32);
void sub_020807B4(void);
s32 sub_0202A5F4(void);
u32 sub_020807F4(void);
void sub_0201A154(void *, s32, s32);
void sub_022853F0(void *);
void func_022857DC(void *);
void sub_0204E82C(s32, s32);
void sub_0204E848(s32, s32);
void sub_02285B84(void);
void sub_020686C8(s32, s32);
void sub_0206871C(s32, s32);
u8 sub_020687D0(s32, s32, s32, s32);
s32 sub_0207AAA8(u16, s16, s16, u16, u16);
s32 sub_0207A944(u16, s16, s32, u16, u16);
void sub_0207C034(s32, s16, s16);
void sub_022292B0(void);
void sub_02229298(void);
void sub_021FABA0(void);
void sub_0202E000(s32, s32, s32);
void sub_0202E088(s32, s32, s32);

#define W8(p, off)  (*(u8 *)((p) + (off)))
#define W16(p, off) (*(u16 *)((p) + (off)))
#define W32(p, off) (*(u32 *)((p) + (off)))
#define WP(p, off)  (*(u8 **)((p) + (off)))

void func_ov07_02283EDC(void) {
    u8 *o;
    u8 *p;
    u32 v;

    sub_0202A610(0);
    sub_0202A610(2);
    sub_0202EB88(10);
    o = sub_02082320(func_022843D0, 0x11d);
    g_022A4780 = o;
    W32(o, 0x10) = (u32)func_ov07_02284308;
    W32(o, 0x24) = (u32)data_021357c8;

    /* block A: 0x2C, size 0x0E */
    p = sub_020C6D68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        v = sub_020807F4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    WP(o, 0x2c) = p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block B: 0x30, size 0x0E */
    p = sub_020C6D68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        v = sub_020807F4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    WP(o, 0x30) = p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block C: 0x34, size 0x0E */
    p = sub_020C6D68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        v = sub_020807F4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    WP(o, 0x34) = p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block D: 0x38, size 0x0E */
    p = sub_020C6D68(g_0218EA0C, 0xe, 4);
    if (p != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        v = sub_020807F4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    WP(o, 0x38) = p;
    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0;
    p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; p[13] = 0;

    /* block E: 0x94, size 0xA4, cleared by call */
    p = sub_020C6D68(g_0218EA0C, 0xa4, 4);
    if (p != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        v = sub_020807F4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    W32(o, 0x94) = (u32)p;
    sub_0201A154(p, 0, 0xa4);

    W16(o, 0x1c) = 0;
    W32(o, 0x20) = 0;
    W16(o, 0x28) = 0;
    W16(o, 0x2a) = 0;
    W32(o, 0x3c) = 0xffffffff;
    W32(o, 0x40) = 0xffffffff;
    W32(o, 0x44) = 0xffffffff;
    W32(o, 0x48) = 0xffffffff;
    W32(o, 0x4c) = 0xffffffff;
    W32(o, 0x50) = 0xffffffff;
    W32(o, 0x54) = 0xffffffff;
    W8(o, 0x84) = 0xff;
    W8(o, 0x85) = 0xff;
    W8(o, 0x86) = 0xff;
    W8(o, 0x87) = 0xff;
    W8(o, 0x88) = 0xff;
    W16(o, 0x98) = 0xffff;

    sub_022853F0(o);
    func_022857DC(o);
    sub_0204E82C(2, 1);
    sub_0204E848(2, 1);
    sub_02285B84();
    sub_020686C8(1, 2);
    sub_0206871C(0, 2);
    W8(o, 0x84) = sub_020687D0(0xa, 1, 0, 0);

    W32(o, 0x5c) = sub_0207AAA8(0x1e6, 0, 0, 0xf, 0);
    v = sub_0207A944(0x16d, 0x10, 0xa8, 0xf, 0);
    W32(o, 0x58) = v;
    sub_0207C034(v, 1, -1);
    W32(o, 0x60) = sub_0207A944(0x184, 0xa4, 0xb0, 0xe, 0);

    sub_022292B0();
    sub_02229298();
    sub_021FABA0();
    sub_0202E000(0, 0, 4);
    sub_0202E088(0, 0, 4);
}
