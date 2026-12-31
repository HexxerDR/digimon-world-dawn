#include "types.h"

/* State machine: the state is a u16 at self+0x1c. Cases that fall through to the
   common tail (0x022A6470) increment the state first; cases that return do their own
   increment. Full case set from the ROM's dispatch tree (empty state 0x19 waits for a callback). */

#define ST (*(u16 *)(self + 0x1c))
#define OBJ2C (*(u8 **)(self + 0x2c))
#define OBJ28 (*(u8 **)(self + 0x28))
#define OBJ30 (*(u8 **)(self + 0x30))
#define Q8 (*(s16 *)(*(u8 **)(self + 0x34) + 8))

extern u8 *g_022A91C0;

u8 *sub_0208245c(void);
void sub_022a6fe4(u8 *);
s32 sub_0207aaa8(u16, s16, s16, s32, s32);
void sub_0207d260(s32, u16);
s32 sub_0207a944(u16, s16, s32, u16, u16);
void sub_0207c21c(s32, s32);
u8 sub_020687d0(s32, s32, s32, s32);
u8 sub_022a74a0(s32, s32);
u8 sub_022a7500(s32, s32);
u8 sub_022a756c(s32, s32);
void sub_022a77e0(u8 *);
void sub_022a7ac4(u8 *);
void sub_0202e000(s32, s32, s32);
void sub_0202e088(s32, s32, s32);
s32 sub_0204cf44(void);
void sub_02067cc0(void *);
void sub_0207445c(s32, s32, s32, s32);
u8 sub_02067db4(s32);
s32 sub_0207448c(s32);
void sub_022a7720(u8 *);
void sub_022a7fd8(u8 *);
void sub_022a8284(u8 *);
void sub_022a76ac(u8 *);
s32 sub_0207c034(s32, s32, s32);
void sub_0207c284(s32, s32);
void sub_0207fc20(s32);
void sub_022a7ef4(u8 *);
void sub_022a8a6c(u8 *);
void sub_02067fa8(void *);
void sub_0202e110(s32, s32, s32);
void sub_0202e1bc(s32, s32, s32);
void sub_0204f99c(s32);
void sub_022a7c04(void);
void sub_022a4e14(u8 *);
void sub_022a7300(void);
void sub_02078658(s32);
s32 sub_02079f30(void);
s32 sub_02032ae4(s32);
void sub_02081cc4(void);
void sub_02081cdc(void);
void sub_0202eb88(s32);
void sub_02067670(void *, s32, s32);
void sub_022a89dc(u8 *);
void sub_022a7c1c(u8 *);
void sub_0204bfa4(s32);
void sub_0205b154(s16, s16);
void sub_0205b1a4(s16, s16);
void sub_0205b1ec(u8);
void sub_022a8f50(u8 *);
void sub_022a67c4(u8 *);
void sub_022a8f34(void);
void sub_022a7b9c(u8 *);
void sub_022a64e4(u8 *);
s32 sub_02080abc(void);
s32 sub_0208113c(void);
u8 *sub_0207e8e0(s32);
void sub_0207e9d8(s32, s32);
s32 sub_0207e8ec(s32);
s32 sub_02028d40(s32, s32);
s32 sub_0207c0bc(s32);
s32 sub_020778ac(s32);
void sub_0205ffa0(s32, s32);
void sub_0205ffb8(s32);
void sub_022a8e78(s32, s32, s32);
void sub_022a7a64(u8 *);
void sub_022a77bc(u8 *);
void sub_022a80a8(u8 *);
void sub_022a835c(u8 *);
void sub_022a7704(u8 *);
void sub_020677e0(void);
s32 sub_0202eafc(s32);
u32 *sub_02033c34(s32);
s32 sub_02032b74(void);
void sub_022a7d24(u8 *);
void sub_022a7e0c(u8 *);
void sub_022a7f40(u8 *);
void sub_022a7f8c(u8 *);
u8 sub_02068024(s32);
s32 sub_0208114c(void);
s32 sub_0207fd5c(void);
void sub_022a5218(void);
void sub_022a4cc0(u8 *);
void sub_020823d8(u8 *);


typedef struct {
    u8 kind;
    u8 pad;
    u16 f2;
    u16 f4;
    u16 f6;
} Ov11Msg;

typedef struct {
    u8 kind;
    u8 mode;
} Ov11Msg2;

void func_ov11_022A52FC(void)
{
    s32 r4;
    u8 *self;
    s32 r6;

    self = sub_0208245c();

    switch (ST) {
    case 0x0:
        sub_022a6fe4(self);
        *(u16 *)(self + 0x9a) = 0xb0;
        *(u16 *)(self + 0x9c) = 0xa0;
        *(s32 *)(self + 0x74) = sub_0207aaa8(0x247, 0xb0, 0xa0, 0, 0);
        sub_0207d260(*(s32 *)(self + 0x74), 1);
        *(s32 *)(self + 0x78) = sub_0207a944(0x241, 0, 0, 1, 0);
        *(s32 *)(self + 0x7c) = sub_0207a944(0x242, 0, 0, 1, 0);
        *(s32 *)(self + 0x80) = sub_0207a944(0x243, 0, 0, 1, 0);
        *(s32 *)(self + 0x84) = sub_0207a944(0x244, 0, 0, 1, 0);
        sub_0207d260(*(s32 *)(self + 0x78), 2);
        sub_0207d260(*(s32 *)(self + 0x7c), 2);
        sub_0207d260(*(s32 *)(self + 0x80), 2);
        sub_0207d260(*(s32 *)(self + 0x84), 2);
        *(s32 *)(self + 0x58) = sub_0207a944(0x1e9, 0, 0, 6, 0);
        sub_0207d260(*(s32 *)(self + 0x58), 1);
        *(s32 *)(self + 0x88) = sub_0207a944(0x246, 0x4e, 0x5c, 2, 0);
        sub_0207d260(*(s32 *)(self + 0x88), 2);
        *(s32 *)(self + 0x8c) = sub_0207a944(0x245, 0x44, 0x3a, 3, 0);
        sub_0207c21c(*(s32 *)(self + 0x8c), 0x10);
        sub_0207d260(*(s32 *)(self + 0x8c), 2);
        *(s32 *)(self + 0x54) = sub_0207a944(0x16e, 4, 0xc0, 0xf, 0);
        *(u8 *)(self + 0x94) = sub_020687d0(0, 1, -0x10, 3);
        *(u8 *)(self + 0x95) = sub_022a74a0(0x20, 1);
        sub_022a77e0(self);
        sub_022a7ac4(self);
        *(s16 *)(OBJ2C + 0) = -0xd0;
        *(u16 *)(OBJ2C + 2) = 0x2e;
        *(u16 *)(OBJ2C + 4) = 0x64;
        *(u16 *)(OBJ2C + 6) = 0x64;
        *(u16 *)(OBJ2C + 8) = 0x40;
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        ST++;
        break;

    case 0x1: {
        Ov11Msg msg;
        if (sub_0204cf44() != 0)
            break;
        msg.kind = *(u8 *)(self + 0x94);
        msg.f2 = 1; msg.f4 = 3; msg.f6 = 1;
        sub_02067cc0(&msg);
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0xe; msg.f4 = 1; msg.f6 = 1;
        sub_02067cc0(&msg);
        sub_0207445c(0, (s32)OBJ2C, -0x60, 6);
        *(u16 *)(OBJ2C + 0xa) = 0;
        *(s16 *)(OBJ2C + 8) = *(s16 *)(OBJ2C + 8) - 0xa0;
        ST++;
        break;
    }

    case 0x2: {
        s32 r0;
        s32 r3;
        r4 = sub_02067db4(*(u8 *)(self + 0x94));
        r6 = sub_02067db4(*(u8 *)(self + 0x95));
        r0 = sub_0207448c(0);
        if (*(s16 *)(OBJ2C + 0xa) <= -0x60) {
            r3 = 1;
        } else {
            *(s16 *)(OBJ2C + 0xa) = *(s16 *)(OBJ2C + 0xa) - 4;
            *(s16 *)(OBJ2C + 8) = *(s16 *)(OBJ2C + 8) - 4;
            r3 = 0;
        }
        if (r4 && r6 && r0 && r3)
            ST++;
        break;
    }

    case 0x3:
        ST++;
        break;

    case 0x4:
        sub_022a7720(self);
        sub_022a7fd8(self);
        sub_022a8284(self);
        sub_022a76ac(self);
        sub_0207c034(*(s32 *)(self + 0x88), 1, 1);
        sub_0207c284(*(s32 *)(self + 0x8c), 0x10);
        ST = 0xa;
        break;

    case 0xa: {
        u8 *p = sub_0207e8e0(*(s32 *)(self + 0x40));
        if (p[0x1e] == 0 && p[0x1f] == 0 && Q8 == 0) {
            if (sub_02080abc() & 0x200)
                Q8 = 1;
            else if (sub_02080abc() & 0x100)
                Q8 = 2;
        }
        switch (Q8) {
        case 1:
            if (sub_0208113c() != 0) {
                Q8 = 0;
                break;
            }
            sub_0207e9d8(*(s32 *)(self + 0x40), 4);
            if (sub_0207e8ec(*(s32 *)(self + 0x40)) % *(s16 *)(p + 0x36) == 0) {
                Q8 = 0;
                p[0x1f] = 1;
            }
            break;
        case 2:
            if (sub_0208113c() != 0) {
                Q8 = 0;
                break;
            }
            sub_0207e9d8(*(s32 *)(self + 0x40), -4);
            if (sub_0207e8ec(*(s32 *)(self + 0x40)) % *(s16 *)(p + 0x36) == 0) {
                Q8 = 0;
                p[0x1f] = 1;
            }
            break;
        }
        if (p[0x1e] != 0 || Q8 != 0) {
            sub_0207c034(*(s32 *)(self + 0x88), 0, 1);
        } else if (p[0x1f] == 1 && sub_0207c0bc(*(s32 *)(self + 0x88)) == 0) {
            sub_0207c034(*(s32 *)(self + 0x88), 1, 1);
        }
        *(s16 *)(OBJ2C + 8) = (s16)sub_0207e8ec(*(s32 *)(self + 0x40));
        *(s16 *)(OBJ30 + 2) = (s16)sub_020778ac(*(s32 *)(self + 0x38));
        sub_0205ffa0(*(s32 *)(self + 0x48), *(s16 *)(OBJ30 + 2));
        if (*(s16 *)(OBJ30 + 2) != *(s16 *)(OBJ30 + 4)) {
            *(s16 *)(OBJ30 + 4) = *(s16 *)(OBJ30 + 2);
            sub_022a8e78((s32)(OBJ28 + 0x2024), *(s32 *)(OBJ28 + 0x7c), *(s16 *)(OBJ30 + 2));
            sub_0205ffb8(*(s32 *)(self + 0x4c));
            *(s32 *)(self + 0x20) = (*(s16 **)(OBJ28 + 0x7c))[*(s16 *)(OBJ30 + 2) + *(s16 *)(OBJ30 + 8)];
            sub_022a8f34();
            sub_022a7b9c(self);
        }
        sub_022a64e4(self);
        break;
    }

    case 0x2332:
        sub_0204bfa4(3);
        sub_022a7a64(self);
        sub_022a7c04();
        sub_022a77bc(self);
        sub_022a80a8(self);
        sub_022a835c(self);
        sub_022a7704(self);
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        ST++;
        break;

    case 0x2333:
        if (sub_0204cf44() == 0)
            ST = 0x384;
        break;

    case 0x3f2: {
        Ov11Msg msg;
        sub_020677e0();
        sub_022a77bc(self);
        sub_022a80a8(self);
        sub_022a835c(self);
        sub_022a7704(self);
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0x20; msg.f4 = 1; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x3f3:
        if (sub_02067db4(*(u8 *)(self + 0x95)) != 0)
            ST++;
        break;

    case 0x3f4: {
        u8 a = *(u8 *)(self + 0x95);
        if (a != 0xff) {
            sub_0204f99c(a);
            *(u8 *)(self + 0x95) = 0xff;
        }
        sub_022a7a64(self);
        if (sub_0202eafc(0xe6b) == 0) {
            u32 *p = sub_02033c34(*(s32 *)(self + 0x20));
            if (p != 0 && (((*p) << 2) >> 22) < 0x64) {
                sub_0204bfa4(4);
                ST = 0x1784;
            } else if (sub_02032b74() == -1) {
                sub_0204bfa4(4);
                ST = 0x139c;
            } else {
                sub_0204bfa4(1);
                ST = 0x14;
            }
        } else {
            sub_0204bfa4(1);
            ST = 0x14;
        }
        break;
    }

    case 0x139c:
        *(u8 *)(self + 0x96) = sub_022a7500(0x20, 6);
        sub_022a7d24(self);
        ST++;
        break;

    case 0x139d: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x139e:
        if (sub_02067db4(*(u8 *)(self + 0x96)) != 0) {
            ST++;
            sub_02067670(self + 0x1c, 0x13a0, 2);
        }
        break;

    case 0x139f:
        if ((sub_02080abc() & 1) || sub_0208114c() != 0) {
            sub_020677e0();
            ST++;
        }
        break;

    case 0x13a0: {
        Ov11Msg2 m;
        sub_022a7f40(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        sub_0204bfa4(3);
        ST++;
        break;
    }

    case 0x13a1:
        if (sub_02068024(*(u8 *)(self + 0x96)) != 0)
            ST++;
        break;

    case 0x13a2:
        ST = 0x1e;
        break;

    case 0x1784:
        *(u8 *)(self + 0x96) = sub_022a7500(0x20, 6);
        sub_022a7e0c(self);
        ST++;
        break;

    case 0x1785: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x1786:
        if (sub_02067db4(*(u8 *)(self + 0x96)) != 0) {
            ST++;
            sub_02067670(self + 0x1c, 0x1788, 2);
        }
        break;

    case 0x1787:
        if ((sub_02080abc() & 1) || sub_0208114c() != 0) {
            sub_020677e0();
            ST++;
        }
        break;

    case 0x1788: {
        Ov11Msg2 m;
        sub_022a7f8c(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        ST++;
        break;
    }

    case 0x1789:
        if (sub_02068024(*(u8 *)(self + 0x96)) != 0)
            ST++;
        break;

    case 0x178a:
        ST = 0x1e;
        break;

    case 0x14:
        *(u8 *)(self + 0x96) = sub_022a7500(0x20, 6);
        *(u8 *)(self + 0x97) = sub_022a756c(0x20, 0xe);
        sub_022a7c1c(self);
        ST++;
        break;

    case 0x15: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        msg.kind = *(u8 *)(self + 0x97);
        msg.f2 = 3; msg.f4 = 0xe; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x16: {
        s32 r4 = sub_02067db4(*(u8 *)(self + 0x96));
        s32 r0 = sub_02067db4(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x17:
        sub_02067670(self + 0x1c, 0x2341, 2);
        sub_022a89dc(self);
        ST = 0x19;
        break;

    case 0x19:
        break;

    case 0x401: {
        Ov11Msg2 m;
        sub_022a7ef4(self);
        sub_022a8a6c(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        m.kind = *(u8 *)(self + 0x97);
        m.mode = 2;
        sub_02067fa8(&m);
        ST++;
        break;
    }

    case 0x402: {
        s32 r4 = sub_02068024(*(u8 *)(self + 0x96));
        s32 r0 = sub_02068024(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x403:
        ST++;
        break;

    case 0x404:
        ST = 0x64;
        break;

    case 0x2341: {
        Ov11Msg2 m;
        sub_022a7ef4(self);
        sub_022a8a6c(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        m.kind = *(u8 *)(self + 0x97);
        m.mode = 2;
        sub_02067fa8(&m);
        sub_0204bfa4(3);
        ST++;
        break;
    }

    case 0x2342: {
        s32 r4 = sub_02068024(*(u8 *)(self + 0x96));
        s32 r0 = sub_02068024(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x2343:
        ST = 0x1e;
        break;

    case 0x1e: {
        u8 a = *(u8 *)(self + 0x96);
        if (a != 0xff) {
            sub_0204f99c(a);
            *(u8 *)(self + 0x96) = 0xff;
        }
        {
            u8 b = *(u8 *)(self + 0x97);
            if (b != 0xff) {
                sub_0204f99c(b);
                *(u8 *)(self + 0x97) = 0xff;
            }
        }
        *(u8 *)(self + 0x95) = sub_022a74a0(0x20, 1);
        sub_022a77e0(self);
        ST++;
        break;
    }

    case 0x1f: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0xe; msg.f4 = 1; msg.f6 = 1;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x20:
        if (sub_02067db4(*(u8 *)(self + 0x95)) != 0)
            ST++;
        break;

    case 0x21:
        sub_022a7720(self);
        sub_022a7fd8(self);
        sub_022a8284(self);
        sub_022a76ac(self);
        ST = 0xa;
        break;

    case 0x64:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        ST++;
        break;

    case 0x65:
        if (sub_0204cf44() != 0)
            break;
        {
            u8 a = *(u8 *)(self + 0x96);
            if (a != 0xff) {
                sub_0204f99c(a);
                *(u8 *)(self + 0x96) = 0xff;
            }
            {
                u8 b = *(u8 *)(self + 0x97);
                if (b != 0xff) {
                    sub_0204f99c(b);
                    *(u8 *)(self + 0x97) = 0xff;
                }
            }
        }
        sub_022a7c04();
        sub_022a4e14(self);
        ST++;
        return;

    case 0x66:
        sub_022a7300();
        ST++;
        return;

    case 0x67:
        sub_02078658(*(s32 *)(self + 0x20));
        ST++;
        return;

    case 0x68: {
        s32 id = sub_02079f30();
        if (id == 0)
            return;
        *(s32 *)(self + 0x24) = sub_02032ae4(id);
        ST++;
        return;
    }

    case 0x69:
        ST++;
        return;

    case 0x6a:
        sub_02081cc4();
        sub_02081cdc();
        sub_0202eb88(8);
        ST = 0x190;
        return;

    case 0x190:
        sub_0207fc20(*(s32 *)(self + 0x24));
        ST++;
        return;

    case 0x191:
        if (sub_0207fd5c() != 0)
            ST++;
        return;

    case 0x192:
        sub_022a5218();
        ST = 0;
        return;

    case 0x384:
        ST++;
        return;

    case 0x385:
        sub_022a4cc0(self);
        ST++;
        return;

    case 0x386:
        sub_022a7300();
        sub_020823d8(g_022A91C0);
        g_022A91C0 = 0;
        return;
    }

    {
        u8 *o = OBJ2C;
        s16 r4 = *(s16 *)(o + 8);

        if (r4 < 0)
            r4 += 0x100;
        r4 %= 0x100;
        sub_0205b154(*(s16 *)(o + 0), *(s16 *)(o + 2));
        o = OBJ2C;
        sub_0205b1a4(*(s16 *)(o + 4), *(s16 *)(o + 6));
        sub_0205b1ec((u8)r4);
        *(s16 *)(OBJ2C + 8) = (s16)r4;
        sub_022a8f50(self);
        sub_022a67c4(self);
    }
}