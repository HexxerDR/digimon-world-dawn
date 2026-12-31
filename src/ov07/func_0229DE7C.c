#include "types.h"

typedef struct { s32 w[8]; } Z32;
typedef struct { s32 w[10]; } Z40;

typedef struct Work0229DE7C {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    u8 *data;           /* 0x1C */
    u8 pad20[8];
    s32 spr[9];         /* 0x28 */
    s32 cursor[4];      /* 0x4C */
    u16 h5C;
    u8 b5E;
    u8 b5F;
    u8 b60;
    u8 b61;
    u8 b62;
    u8 b63;
    s8 b64;
    u8 pad65;
    u16 h66;
    s16 h68;
    u16 h6A;
    u8 pad6C[4];
    s32 w70;
    s32 w74;
    u16 h78;
    u8 b7A;
    u8 b7B;
    u16 h7C;
    u16 h7E;
    s16 h80;
    s16 h82;
    u8 pad84[4];
    u16 h88;
} Work0229DE7C;

typedef struct Scroll0229DE7C {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s32 wC;
    u8 *data;
    Work0229DE7C *work;
    s32 w18;            /* both handles are used in 0x022A04C0 and 0x0229DC48; next object at 0x022A48A0 */
    s32 w1C;
} Scroll0229DE7C;

extern Scroll0229DE7C g_022A4880;
extern s32 g_022A48C0[6];
extern Z32 g_022A4AC0[5];
extern Z40 g_022A4A20;
extern Z40 g_022A49F8;
extern Z40 g_022A49D0;
extern Z40 g_022A49A8;
extern Z40 g_022A4A98;
extern Z40 g_022A4A48;
extern Z32 g_022A4B60[10];
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void sub_0202A610(s32);
void sub_0202EB88(s32);
void sub_02060494(s32);
void func_021FC63C(s32, s32);
Work0229DE7C *sub_02082320(void (*)(void), s32);
void sub_0229E88C(void);
u8 *sub_020C6D68(s32, s32, s32);
void sub_020807B4(void);
s32 sub_0202A5F4(void);
u32 sub_020807F4(void);
void *sub_0201A154(void *, s32, u32);
void sub_022A2E70(Work0229DE7C *);
void sub_022A2B94(u8 *);
void sub_022A2C18(u8 *);
void sub_022A2CB4(u8 *);
void sub_022A2D70(u8 *);
void *sub_022A2E34(u8 *);
s32 sub_02033064(void);
s16 sub_02033124(void);
void sub_022A02C0(void);
void sub_022A04C0(void);
void sub_022A2EC0(void);
void sub_022A0814(void);
void sub_022A0920(void);
void sub_0205B154(s16, s16);
void sub_0207A6A4(s32, s32, s32, s32, s32, s32);
void sub_0207A7F0(s32, s32, s32, s32, s32, s32);
void sub_0207D260(s32, s32);
void sub_0207D298(s32, s32);
s32 sub_0207A944(u16, s32, s32, s32, u16);
void sub_0207C21C(s32, s32);
void sub_022A3B38(void);
void sub_0204C19C(void);
void sub_0204C1B4(void);

void func_ov07_0229DE7C(void)
{
    Work0229DE7C *work;
    u8 *data;

    sub_0202A610(2);
    sub_0202A610(4);

    __clear(g_022A48C0, sizeof(g_022A48C0));
    g_022A4880.wC = -1;
    __clear(g_022A4AC0, sizeof(g_022A4AC0));
    __clear(&g_022A4A20, sizeof(g_022A4A20));
    __clear(&g_022A49F8, sizeof(g_022A49F8));
    __clear(&g_022A49D0, sizeof(g_022A49D0));
    __clear(&g_022A49A8, sizeof(g_022A49A8));
    __clear(&g_022A4A98, sizeof(g_022A4A98));
    __clear(&g_022A4A48, sizeof(g_022A4A48));
    __clear(g_022A4B60, sizeof(g_022A4B60));

    sub_0202EB88(8);
    sub_02060494(0x40);
    func_021FC63C(0x200, -1);
    func_021FC63C(-1, 0x200);

    work = sub_02082320(sub_0229E88C, 0x11D);
    g_022A4880.work = work;
    work->w10 = 0;
    work->h88 = 0;

    data = sub_020C6D68(g_0218EA0C, 0x11BFC, 4);
    if (data != 0) {
        sub_020807B4();
    }
    if (sub_0202A5F4() != 0) {
        u32 used = sub_020807F4();

        if (used <= g_0218EA10) {
            used = g_0218EA10;
        }
        g_0218EA10 = used;
    }
    work->data = data;
    sub_0201A154(data, 0, 0x11BFC);

    sub_022A2E70(work);
    g_022A4880.data = work->data;
    sub_022A2B94(work->data);
    sub_022A2C18(work->data + 0x748);
    sub_022A2CB4(work->data + 0xE90);
    sub_022A2D70(work->data + 0x15D8);
    sub_022A2E34(work->data + 0x1D20);

    work->spr[8] = -1;
    work->h5C = 0;
    work->b5E = 0xFF;
    work->b63 = 0;
    work->b64 = 8;
    work->h66 = 0;
    work->h68 = -1;
    work->h6A = 0x1F5 - work->b64;
    work->b7A = 0;
    work->h7C = 0;
    work->h78 = 0;
    work->b7B = 0;
    work->h7E = 0;
    work->h82 = sub_02033064();
    work->h80 = sub_02033124();

    work->spr[0] = -1;
    work->spr[1] = -1;
    work->spr[2] = -1;
    work->spr[3] = -1;
    work->spr[4] = -1;
    work->spr[5] = -1;
    work->spr[6] = -1;
    work->spr[7] = -1;
    work->spr[8] = -1;
    work->b5E = 0xFF;
    work->b5F = 0xFF;
    work->b61 = 0xFF;
    work->b62 = 0xFF;
    work->b60 = 0xFF;
    work->w70 = 0;
    work->w74 = 0;

    sub_022A02C0();
    sub_022A04C0();

    g_022A4880.h2 = 0;
    g_022A4880.h6 = 0;
    g_022A4880.hA = 0;
    g_022A4880.h8 = 0;
    g_022A4880.h0 = 0;
    g_022A4880.h4 = 0;

    sub_022A2EC0();
    sub_022A0814();
    sub_022A0920();

    g_022A4880.h0 = -0xD0;
    sub_0205B154(-0xD0, g_022A4880.h4);

    sub_0207A6A4(0x18A, 0xA4, 0xB0, 0xC, 0, 0x10);
    sub_0207D260(0x10, 0);
    sub_0207A6A4(0x1E8, 0, 0, 0, 0, 0);
    sub_0207A7F0(0x1E8, 0, 0x120, 0, 0, 0);
    sub_0207A6A4(0x247, 0x48, -0x90, 5, 0, 5);
    sub_0207D260(5, 1);
    sub_0207A7F0(0x247, 0x48, 0x90, 1, 0, 1);
    sub_0207D298(5, 0);

    work->cursor[0] = sub_0207A944(0x241, 0, 0, 2, 0);
    work->cursor[1] = sub_0207A944(0x242, 0, 0, 2, 0);
    work->cursor[2] = sub_0207A944(0x243, 0, 0, 2, 0);
    work->cursor[3] = sub_0207A944(0x244, 0, 0, 2, 0);

    sub_0207A6A4(0x246, 0x4E, 0x5C, 7, 0, 0xA);
    sub_0207A6A4(0x245, 0x44, 0x3A, 8, 0, 0xB);
    sub_0207C21C(0xB, 0x10);
    sub_0207D260(0xB, 1);
    sub_022A3B38();
    sub_0207A6A4(0x16C, 0xC, 0xA8, 0xA, 0, 0xE);
    sub_0207A6A4(0x16D, 0x44, 0xA8, 0xA, 0, 0x11);
    sub_0204C19C();
    sub_0204C1B4();
}